package main

import (
	"archive/tar"
	"compress/bzip2"
	"compress/gzip"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"os"
	"path"
	"path/filepath"
	"strings"
	"time"

	toml "github.com/pelletier/go-toml/v2"
)

type ArchiveType string

const (
	ArchiveTarGz      ArchiveType = "tar.gz"
	ArchiveTarBz2     ArchiveType = "tar.bz2"
	ArchiveHeaderFile ArchiveType = "header"
	ArchiveUnknown    ArchiveType = "unknown"
)

func compressedType(filename string) ArchiveType {
	lower := strings.ToLower(filename)
	switch {
	case strings.HasSuffix(lower, ".tar.gz"), strings.HasSuffix(lower, ".tgz"):
		return ArchiveTarGz
	case strings.HasSuffix(lower, ".tar.bz2"), strings.HasSuffix(lower, ".tbz2"):
		return ArchiveTarBz2
	case strings.HasSuffix(lower, ".h"), strings.HasSuffix(lower, ".hpp"):
		return ArchiveHeaderFile
	default:
		return ArchiveUnknown
	}
}

func copyFile(srcPath, destPath string) error {
	src, err := os.Open(srcPath)
	if err != nil {
		return err
	}
	defer src.Close()

	dst, err := os.Create(destPath)
	if err != nil {
		return err
	}
	defer dst.Close()

	_, err = io.Copy(dst, src)
	return err
}

type Dep struct {
	Name string
	Dir  string
	URLs map[string]string `toml:"urls"`
}

type Config struct {
	Deps []Dep `toml:"dep"`
}

func readThirdPartyMd(projectDir string) []Dep {
	dir := fmt.Sprintf("%s/THIRD_PARTY.toml", projectDir)
	data, err := os.ReadFile(dir)
	if err != nil {
		panic(err)
	}

	var cfg Config
	if err := toml.Unmarshal(data, &cfg); err != nil {
		panic(err)
	}

	return cfg.Deps
}

func printDeps(deps []Dep) {
	for _, d := range deps {
		fmt.Printf("name: %s\n", d.Name)
		fmt.Printf("dir: %s\n", d.Dir)
		for k, v := range d.URLs {
			fmt.Printf("url: %s %s\n", k, v)
		}
		fmt.Printf("\n")
	}
}

type progressReader struct {
	reader      io.Reader
	total       int64
	downloaded  int64
	lastPrinted time.Time
}

func (pr *progressReader) Read(p []byte) (int, error) {
	n, err := pr.reader.Read(p)
	if n > 0 {
		pr.downloaded += int64(n)
		if time.Since(pr.lastPrinted) >= 250*time.Millisecond || err == io.EOF {
			pr.printProgress(false)
			pr.lastPrinted = time.Now()
		}
	} else if n == 0 || err == io.EOF {

		pr.printProgress(true)
	}
	return n, err
}

func (pr *progressReader) printProgress(done bool) {
	mb := float64(pr.downloaded) / (1024 * 1024)
	if pr.total > 0 {
		pct := float64(pr.downloaded) / float64(pr.total) * 100
		totalMB := float64(pr.total) / (1024 * 1024)
		fmt.Printf("\rDownloading: %.1f%% (%.2f / %.2f MB)", pct, mb, totalMB)
	} else {
		fmt.Printf("\rDownloading: %.2f MB", mb)
	}

	if done {
		fmt.Println()
	}
}

func downloadFile(rawURL string, filename string) error {

	var logOut io.Writer = os.Stdout
	client := &http.Client{}
	fmt.Fprintf(logOut, "Starting download from %s\n", rawURL)
	resp, err := client.Get(rawURL)
	if err != nil {
		return err
	}
	defer resp.Body.Close()

	if resp.StatusCode != http.StatusOK {
		return fmt.Errorf("unexpected status %d for %s", resp.StatusCode, rawURL)
	}

	out, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer out.Close()

	pr := &progressReader{
		reader: resp.Body,
		total:  resp.ContentLength,
	}

	if _, err := io.Copy(out, pr); err != nil {
		return err
	}

	fmt.Fprintf(logOut, "Saved file to %s\n", filename)
	return err
}

func depTargetURL(dep Dep, platform string) (string, bool) {

	url, ok := dep.URLs["all"]

	if ok {
		return url, ok
	} else {

		url, ok = dep.URLs[platform]

		if !ok {
			fmt.Printf("Dependency not available for: %s \n", platform)
			return "", ok
		} else {
			return url, ok

		}
	}

}

func extractBaseURL(rawURL string) (string, error) {
	parsedURL, err := url.Parse(rawURL)

	if err != nil {
		return "", fmt.Errorf("invalid URL %w", err)
	}

	filename := path.Base(parsedURL.Path)
	if filename == "" || filename == "." || filename == "/" {
		return "", fmt.Errorf("could not determine filename from URL path %q", parsedURL.Path)
	}

	return filename, nil

}

func extractArchive(srcPath, destDir string, fileType ArchiveType, stripComponents int) error {
	switch fileType {
	case ArchiveTarGz:
		return extractTarGz(srcPath, destDir, stripComponents)
	case ArchiveTarBz2:
		return extractTarBz2(srcPath, destDir, stripComponents)
	default:
		return fmt.Errorf("unsupported archive type %q for file: %s", fileType, srcPath)
	}
}

func extractTarGz(srcPath, destDir string, stripComponents int) error {
	file, err := os.Open(srcPath)
	if err != nil {
		return err
	}
	defer file.Close()

	gzReader, err := gzip.NewReader(file)
	if err != nil {
		return err
	}
	defer gzReader.Close()

	return extractTar(gzReader, destDir, stripComponents)
}

func extractTarBz2(srcPath, destDir string, stripComponents int) error {
	file, err := os.Open(srcPath)
	if err != nil {
		return err
	}
	defer file.Close()

	bzReader := bzip2.NewReader(file)
	return extractTar(bzReader, destDir, stripComponents)
}

func extractTar(r io.Reader, destDir string, stripComponents int) error {
	tarReader := tar.NewReader(r)
	cleanDest := filepath.Clean(destDir) + string(os.PathSeparator)

	for {
		header, err := tarReader.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return err
		}

		// Strip leading folder(s) like "cglm-0.9.7/"
		parts := strings.Split(filepath.ToSlash(header.Name), "/")
		if len(parts) <= stripComponents {
			continue
		}
		strippedName := filepath.Join(parts[stripComponents:]...)
		if strippedName == "" || strippedName == "." {
			continue
		}

		targetPath := filepath.Join(destDir, strippedName)

		// Prevent path traversal (Zip Slip)
		if !strings.HasPrefix(filepath.Clean(targetPath)+string(os.PathSeparator), cleanDest) {
			return fmt.Errorf("illegal file path in archive: %s", header.Name)
		}

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(targetPath, os.FileMode(header.Mode)); err != nil {
				return err
			}
		case tar.TypeReg:
			if err := os.MkdirAll(filepath.Dir(targetPath), 0o755); err != nil {
				return err
			}

			outFile, err := os.OpenFile(targetPath, os.O_CREATE|os.O_RDWR|os.O_TRUNC, os.FileMode(header.Mode))
			if err != nil {
				return err
			}

			if _, err := io.Copy(outFile, tarReader); err != nil {
				outFile.Close()
				return err
			}
			outFile.Close()
		}
	}

	return nil
}

func cleanDir(dir string) {
	if err := os.RemoveAll(dir); err != nil {
		fmt.Printf("Warning: failed to remove temp directory %s: %v\n", dir, err)
	}
}

func setDeps(projectDir string, platform string, deps []Dep) {
	tempDir, err := os.MkdirTemp("", "pilot-*")
	if err != nil {
		panic(err)
	}
	defer cleanDir(tempDir)

	fmt.Printf("Downloading deps in %s... \n", tempDir)

	for _, d := range deps {
		depPath := path.Join(projectDir, d.Dir) //fmt.Sprintf("%s/%s", projectDir, d.Dir) //this should be a path.join
		fmt.Printf("Creating directory: %s\n", depPath)
		err := os.MkdirAll(depPath, 0o755)
		if err != nil {
			panic(err)
		}

		depURL, ok := depTargetURL(d, platform)

		if !ok {
			continue
		}

		baseURL, err := extractBaseURL(depURL)

		if err != nil {
			fmt.Println(err)
			continue
		}

		fileName := path.Join(tempDir, baseURL)

		err = downloadFile(depURL, fileName)
		if err != nil {
			fmt.Println(err)
			continue
		}

		archiveType := compressedType(fileName)

		if archiveType == ArchiveHeaderFile {
			destFile := filepath.Join(depPath, baseURL)
			if err := copyFile(fileName, destFile); err != nil {
				fmt.Printf("Failed to copy %s: %v\n", fileName, err)
			}
			continue
		}

		if err := extractArchive(fileName, depPath, archiveType, 1); err != nil {
			fmt.Printf("Failed to extract %s: %v\n", fileName, err)
			continue
		}

	}

}

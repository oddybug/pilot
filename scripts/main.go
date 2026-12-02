package main

import (
	"fmt"
	"path/filepath"
	"runtime"

	//toml "github.com/pelletier/go-toml/v2"
	"os"
)

type Project struct {
	Dir string
}

func detectPlatform() string {
	switch runtime.GOOS {
	case "linux":
		return "linux"
	case "windows":
		return "windows"
	case "darwin":
		return "mac"
	default:
		return "unknowkn"
	}
}

func findProjectRoot() (string, error) {
	dir, err := os.Getwd()
	if err != nil {
		return "", fmt.Errorf("getwd error: %w", err)
	}

	for {
		if _, err := os.Stat(filepath.Join(dir, "CMakeLists.txt")); err == nil {
			return dir, nil
		}

		parent := filepath.Dir(dir)
		if parent == dir {
			break
		}
		dir = parent
	}

	return "", fmt.Errorf("could not locate project root: CMakeLists.txt not found")
}

func main() {
	fmt.Println("Setting dependencies...")
	platform := detectPlatform()
	fmt.Printf("Current platform: %s\n", platform)

	root, err := findProjectRoot()

	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}

	fmt.Printf("Project directory: %s\n", root)

	var p Project
	p.Dir = root

	deps := readThirdPartyMd(p.Dir)
	printDeps(deps)

	tpDir := fmt.Sprintf("%s/%s", root, "third_party")
	fmt.Printf("Project third party directory: %s\n", tpDir)

	fmt.Println("Downloading dependencies...")
	setDeps(tpDir, platform, deps)
	fmt.Println("Done")

}

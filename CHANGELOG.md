# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Template]

### Added

### Changed

### Deprecated

### Removed

### Fixed

### Security

### Other


## [Unreleased]

### Added

- Project is now under MIT License.
- Generic now has bitset_*_T type. Check bitset.h for more details of the API.

### Fixed

- `make docs` now do not overwrite build type over an existing build.

### Other

- Enchanced documention.

## [0.0.1] - 2026-12-05

### Added

- This changelog
- Golang is now the default scripting language for the project.
- Support for documenting the project with Doxygen 
- Third party libraries can now be set up autommaticaly by runing `make deps`
  command in the root directory of the project
- Documentation can be now generated with `make docs` command in the root
  directory of the project
- Doxygen is the main tool for documentation of the engine.
- Tests now can be developed under the tests and are integrated with the
  CMakeWorkflow
- Improvements for the `generic` library including a priority queue  (check
  `gen_priority_q_*`) and a wrapper for malloc (check `gen_malloc`);

### Changed

- UI module is now developed in a separate repository called [bird].(https://github.com/oddybug/bird)



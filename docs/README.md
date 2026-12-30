# Notium Documentation

Welcome to the Notium documentation. Notium is a lightweight, modal terminal-based text editor written in C using the ncurses library. It draws inspiration from Vim's modal editing philosophy while maintaining its own unique implementation.

## Table of Contents

1. [Getting Started](getting-started.md)
2. [Architecture Overview](architecture.md)
3. [Core Components](core-components.md)
4. [Data Structures](data-structures.md)
5. [Mode System](modes.md)
6. [Input Handling](input-handling.md)
7. [Buffer Management](buffer-management.md)
8. [File Operations](file-operations.md)
9. [Building and Development](building.md)
10. [Contributing](contributing.md)

## Quick Links

- **Project Repository**: Check the main README.md for build instructions
- **Report Issues**: Use the project's issue tracker
- **Discussions**: Share ideas and ask questions

## Overview

Notium is designed to provide a familiar modal editing experience in the terminal. The project is structured around several key principles:

- **Modular Design**: Functionality is separated into focused modules
- **Modal Editing**: Distinct modes for different editing tasks (INSERT, NORMAL, VISUAL)
- **Dynamic Memory**: Efficient buffer management that grows as needed
- **ncurses UI**: Clean terminal interface with proper screen management

## Project Status

Notium is currently under active development. The core editing functionality is in place, with ongoing work to expand features and improve stability.

**Current Branch**: `feature/ansi-parsing`

## Documentation Structure

Each section of this documentation covers a specific aspect of Notium:

- **Getting Started** walks you through installation and first use
- **Architecture Overview** explains the high-level design
- **Core Components** details each module and its responsibilities
- **Data Structures** documents the key structs and their relationships
- **Mode System** covers how the modal editing works
- **Input Handling** explains keyboard input processing
- **Buffer Management** details memory management strategies
- **File Operations** covers reading and writing files
- **Building and Development** provides information for contributors

---

*Last updated: December 30, 2026*

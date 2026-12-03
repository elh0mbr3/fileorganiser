# File Organiser

A command-line tool written in C++17 that sorts the files in a folder into subfolders by type, such as Documents, Images and Archives.

> Work in progress. Features are being added step by step.

## Planned features

- Sort files into folders based on their extension
- A dry-run mode that shows what would move without moving anything
- Safe handling of name collisions (never overwrites an existing file)
- A custom target folder (defaults to your Downloads folder)

## Building

You need a C++17 compiler, such as clang++ or g++.

```sh
clang++ -std=c++17 -Wall -o organiser main.cpp
```

## Usage

```sh
./organiser
```

Usage options will be documented here as they are added.

## License

MIT. See [LICENSE](LICENSE).

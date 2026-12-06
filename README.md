# File Organiser

A command-line tool written in C++17 that sorts the files in a folder into subfolders by type, such as Documents, Images and Archives.

> Work in progress. Features are being added step by step.

## Features

- Sorts files into subfolders by extension (Documents, Images, Music, Videos, Code, Archives, Other)
- `--view-only` shows where each file would go without moving anything
- Never overwrites: if a file with the same name exists, it's renamed, for example `report (1).pdf`
- Skips hidden files such as `.DS_Store`
- Works across drives (falls back to copy and delete)

## Building

You need a C++17 compiler, such as clang++ or g++.

```sh
./build.sh
```

## Usage

```sh
./organiser <folder>               # sort the files in <folder>
./organiser <folder> --view-only   # preview without moving anything
```

## License

MIT. See [LICENSE](LICENSE).

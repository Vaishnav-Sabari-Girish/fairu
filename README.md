# `ファイル` (`fairu`)

> [!IMPORTANT]
> Development happens on
> [Codeberg](https://codeberg.org/Vaishnav-Sabari-Girish/fairu) with a mirror in
> [GitHub](https://github.com/Vaishnav-Sabari-Girish/fairu)

This is a terminal-based file manager I built to learn C++.

## How to use

### `amoxide`

If you have [`amoxide`](https://github.com/sassman/amoxide-rs) installed, first
execute `am trust` to trust this repo.

Then build `nob`

```bash
build_nob
```

Then run :

```bash
build
run
```

To check it's version

```bash
run --version 
run -v
```

### Normally

If you do not have `amoxide` installed then follow the below steps:

```bash
clang -o nob nob.c
./nob
./build/fairu
```

To check it's version

```bash
./build/fairu --version
./build/fairu -v
```

### Build using `zig`

> [!NOTE]
> Minimum `zig` version is 0.15.2

You can also build from source using the `zig c++` command. `nob.c`
automatically uses `zig c++` if your `clang` or `gcc` version does not support
C++23.

```bash
zig cc nob.c -o nob    # If you think nob will work (Optional step)

zig c++ -std=c++23 -Wall -Wextra -o build/fairu src/main.cpp # Builds directly without nob
```

## ROADMAP

- [x] Display directories and files in current directory
- [x] Display directories and files in a path which is give as an argument
- [x] Display in basic `tree` format
- [x] Follow `.gitignore`, so ignored files will not be shown unless `--all` or
      `-a` is passed.
- [x] Create a `--help` output.
- [x] Long form (Show file permissions and type)
- [ ] Add lines to the tree output
- [ ] TUI (Similar working to [`yazi`](https://github.com/sxyazi/yazi))

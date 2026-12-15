# `ファイル` (`fairu`)

> [!IMPORTANT]
> Development happens on [Codeberg](https://codeberg.org/Vaishnav-Sabari-Girish/fairu) with a mirror in [GitHub](https://github.com/Vaishnav-Sabari-Girish/fairu)

This is a terminal-based file manager I built to learn C++.


## How to use

### `amoxide`

If you have [`amoxide`](https://github.com/sassman/amoxide-rs) installed, first execute `am trust` to trust this repo.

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

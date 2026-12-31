# GLEW
GLEW provides access to some OpenGL functions that are not available via default OS headers.

Grab the latest source code from https://glew.sourceforge.net/.

## Linux
TODO

## Mac
Copy `build.sh` to the root of the GLEW source code folder. Run the script from the command line:
```sh
./build.sh
```

The library is built to the `out` directory. Copy the `include` and `lib` folders to `Libraries/GLEW/mac`.

## Windows
Pre-built binaries are provided on the website - just download those and copy them to `Libraries/GLEW/win`.
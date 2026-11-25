# NShell

NShell (nsh) is a simple shell that allows you to run commands via a CLI. NShell is written in C++ and has no runtime dependencies.

Note that NShell is very early on in development, and thus does not have all the features of a typical shell like the Bourne and Bash shells; this includes support for environment variables, pipes, input/output redirects, running commands in the background, shell history, all the shell builtins, and other features.

Nevertheless, NShell should work on any POSIX system, but currently has only been built and tested on Linux.

## Building from source

### Requirements

* C++20 compiler (GCC or Clang)
* Build system (Make or Ninja; Ninja Multi-Config is used in provided presets)
* CMake (3.10 or later)
* Git
* Ccache (Optional; speeds up build times)

### Building and Running

* Clone NShell: `git clone https://github.com/DamareonC/nsh.git`
* Move to NShell directory: `cd nsh`
* Generate build files: `cmake --preset ninja-mc` (to use ccache, also pass in: -DCMAKE_CXX_COMPILER_LAUNCHER=ccache)
* Build NShell: `cmake --build build` (Debug build is default; pass in `--config Release` for Release build)
* Run NShell: `./build/Debug/nsh` or `./build/Release/nsh`

### Installing

NShell can be installed via `cmake --install build --config Release --strip`* (may require root privileges). On Linux, NShell will be located at `/usr/local/bin/nsh` by default (this can be changed with the `--prefix` flag, e.g. `--prefix /usr` puts the binary at `/usr/bin/nsh`).

If you wish to package NShell (e.g. as tar.gz, deb, rpm, AppImage and more) or create an installer script, run the `cpack -C Release` command in the `build` directory.
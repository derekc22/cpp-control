# cpp-control

C++20 project scaffold for a control systems library inspired by python-control.

## Build and run on macOS

Install the Xcode Command Line Tools and Homebrew. From the project root, run
the following once to install dependencies and configure a Debug build.

```sh
brew bundle install --no-upgrade
cmake --preset debug
```

Edit `examples/main.cpp`, then use this command after each change.

```sh
cmake --build --preset run
```

This builds the example incrementally and runs it from the project root.
The initial program exits successfully without printing anything.

## Build and test

```sh
cmake --build --preset debug --parallel
ctest --preset debug

cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
cmake --build --preset release --target run
```

The smoke tests use `control::control` to check Eigen vector arithmetic and
CppAD differentiation. They do not call SLICOT routines. GitHub Actions runs both
build configurations on macOS.

## Developer tools

Enable automatic formatting once per clone with
`git config --local core.hooksPath .githooks`. The hook formats each staged
C++ file in full. It also updates the working copy if it matches the staged
version. For partially staged files, the working copy stays untouched, so
`git diff` can show formatting differences alongside your unstaged edits.

CTest discovers GoogleTest cases automatically. Add new test sources to
`tests/CMakeLists.txt`. Configure with `-DBUILD_TESTING=OFF` to skip GoogleTest.

| Command | Purpose |
| --- | --- |
| `cmake --build --preset debug --target format` | Format project C++ files in place |
| `cmake --build --preset debug --target format-check` | Check formatting without editing |
| `cmake --build --preset debug --target tidy` | Run clang-tidy with the Debug compilation database |
| `cmake --build --preset debug --target docs` | Generate HTML at `build/debug/html/index.html` |

The Brewfile includes LLVM and Doxygen. Their targets are available when CMake
finds the tools. After installing a missing tool, rerun `cmake --preset debug`.
CI checks formatting, static analysis, and documentation in the Debug job.

Doxygen reads the README and public headers in `include/`. Document
headers with `@file`, use `@param` and `@return` for functions, and enclose
inline equations in `@f$` delimiters for MathJax.

## Dependencies

- A C++20 compiler, CMake 3.24 or newer, and Make for the supplied presets.
- Eigen 3.4 or newer for matrix and vector types.
- CppAD for automatic differentiation, discovered via `pkg-config` (Homebrew `pkgconf`).
- SLICOT with its CMake package exporting `SLICOT::slicot`. That package
  finds BLAS and LAPACK. Homebrew supplies both through OpenBLAS and installs
  the Fortran runtime with SLICOT.

For a custom installation, set `CMAKE_PREFIX_PATH` to the dependency prefixes
and choose a BLAS provider matching SLICOT with `-DBLA_VENDOR=...` at configure
time. Use `cmake --fresh --preset debug` after changing toolchains or providers.

## Layout

| Path | Purpose |
| --- | --- |
| `include/system/` | Shared linear and nonlinear system models |
| `include/analysis/` | System properties and equilibria |
| `include/control/` | Controllers and controller design |
| `include/estimation/` | State estimation |
| `include/simulation/` | Numerical integration |
| `src/` | Implementation files and private headers |
| `examples/` | Standalone programs |
| `tests/` | CTest executables |
| `cmake/` | Dependency discovery and developer tools |
| `build/<preset>/` | Generated build files and compile_commands.json |

Link new executables with `target_link_libraries(my_app PRIVATE control::control)`.
The library is currently an interface target. When adding the first compiled
source, change `control` to a compiled library, keep its alias, and mark
implementation-only dependencies private.

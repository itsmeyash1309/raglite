# STEP 01: project skeleton

## Goal
Establish the initial project directory structure, configure a C++17 CMake build system, create a minimal runnable entry point, and set up source control exclusions.

## What was built (plain English)
We set up a foundational C++ project skeleton. A root `CMakeLists.txt` instructs CMake on how to compile our code into a runnable program named `raglite`. We wrote a minimal `main.cpp` that outputs a greeting, created essential project directories (`src/`, `include/`, `tests/`, `docs/steps/`, `data/`, `eval/`, `db/`), and configured `.gitignore` to prevent temporary build artifacts and editor settings from being tracked in git.

## Files created / changed
- `CMakeLists.txt`: Build configuration file specifying C++17 and the `raglite` executable target.
- `src/main.cpp`: Main application entry point that prints `"Hello from RAGLite!"`.
- `.gitignore`: Excludes `build/`, `data/corpus/`, `.env`, `.DS_Store`, and IDE configuration files.
- `README.md`: Basic project overview, directory map, and build instructions.
- `docs/steps/STEP-01-project-skeleton.md`: Documentation for Step 01.
- `.gitkeep` files in `include/`, `tests/`, `data/`, `eval/`, `db/` to preserve empty directories in source control.

## Key concepts learned
- **CMake**: A cross-platform tool that generates native build files (like Makefiles or Ninja files) from a single `CMakeLists.txt` recipe.
- **`CMakeLists.txt` syntax**:
  - `cmake_minimum_required`: Ensures features used in the build file are supported by the installed CMake version.
  - `project`: Defines the project name and programming language (CXX for C++).
  - `set(CMAKE_CXX_STANDARD 17)`: Tells the compiler to use C++17 standards.
  - `add_executable`: Defines an executable target and the source files required to build it.
- **Build isolation (`build/` folder)**: Keeping compilation artifacts inside an untracked `build/` folder keeps the source tree clean.

## How to build and run
```bash
mkdir -p build
cd build
cmake ..
cmake --build .
./raglite
```

## Expected output
```text
Hello from RAGLite!
```

## Decisions made and why
- **Out-of-source builds (`build/`)**: Avoids cluttering the source code repository with compiler intermediate files (`.o`, `.d`, etc.).
- **Added `.gitkeep` in empty folders**: Git only tracks files, not empty directories. Adding `.gitkeep` ensures the planned directory layout is preserved.
- **Strict C++17 standard flag**: Enabled `CMAKE_CXX_STANDARD_REQUIRED ON` to fail early if the compiler cannot support C++17.

## Problems hit and how they were fixed
None. Clean initialization.

## My questions and the answers (short)
*Will be updated as questions are discussed.*

## Git: branch, commits, PR link
*(To be recorded by the user)*

# STEP 02: document loader

## Goal
Implement a document loader that traverses a folder recursively, reads all `.md` and `.txt` files into a memory structure (`Document`), and provides a CLI `stats` command to output corpus metrics (document count, total words, largest document).

## What was built (plain English)
We created a document loader module:
1. Defined a `Document` data structure that stores a unique ID, the file path, and its full text content.
2. Implemented recursive folder traversal using C++17 `std::filesystem` to find any `.txt` or `.md` files in subdirectories.
3. Implemented a file reader that opens each file using standard input streams (`ifstream`) and loads its text into memory.
4. Added word counting logic and a CLI command `raglite stats <folder-path>` in `main.cpp` to report document count, total words, and identify the largest document.

## Files created / changed
- `include/document.h`: Defined `Document` struct and declared `load_documents`, `read_file_content`, and `count_words`.
- `src/document.cpp`: Implemented folder walking, file reading, and word counting.
- `src/main.cpp`: Added command-line argument handling for `stats <folder>` and corpus statistics display.
- `CMakeLists.txt`: Added `src/document.cpp` to the build target.
- `docs/steps/STEP-02-document-loader.md`: Step documentation.

## Key concepts learned
- **`std::filesystem::recursive_directory_iterator`**: Iterates through directories and subdirectories automatically without needing manual recursive functions.
- **`path::extension()`**: Extracts file extensions (like `.txt` or `.md`) easily.
- **`std::ifstream` and `rdbuf()`**: `ifstream` opens files for reading; `buffer << file.rdbuf()` transfers the entire file content into memory at high speed.
- **`std::stringstream` for word counting**: Stream extraction (`>> word`) skips whitespace automatically, providing a simple way to count words.

## How to build and run
```bash
# Build the project
cd build
cmake --build .

# Run stats from the project root
cd ..
./build/raglite stats data/corpus
```

## Expected output
```text
=== Corpus Statistics ===
Number of documents: 32
Total word count:    73311
Largest document:    data/corpus/gitcore-tutorial.txt (9890 words)
```

## Decisions made and why
- **Case-insensitive extension check**: Lowercasing extensions before matching ensures `.TXT` or `.MD` files are loaded correctly.
- **Deterministic document ordering**: Sorted collected file paths alphabetically before assigning IDs, ensuring reproducible document IDs across different runs and operating systems.
- **Stream buffer reading**: Reading with `rdbuf()` reads the entire file in one operation, avoiding line-by-line overhead.

## Problems hit and how they were fixed
- **Non-existent or invalid directory path**: Added a safety check with `fs::exists()` and `fs::is_directory()` to provide a friendly error message rather than crashing.

## My questions and the answers (short)
*Will be updated as questions are discussed.*

## Git: branch, commits, PR link
*(To be recorded by the user)*

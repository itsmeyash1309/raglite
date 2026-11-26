# RAGLite

A lightweight Retrieval-Augmented Generation (RAG) system built in C++17 with a custom vector index and evaluation harness.

## Project Structure

- `src/` – C++ source files
- `include/` – Header files
- `tests/` – Unit tests
- `docs/steps/` – Step-by-step progress and learning documentation
- `data/` – Input documents, raw corpus, and benchmark queries
- `eval/` – Evaluation scripts, benchmarks, and metrics
- `db/` – Local vector database files

## Requirements

- CMake 3.15 or newer
- C++17 compiler (e.g. Apple Clang on macOS)

## How to Build and Run

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
./raglite
```

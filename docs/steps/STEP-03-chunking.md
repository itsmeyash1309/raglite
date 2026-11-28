# STEP 03: Chunking

## Goal
Implement a word-based chunking mechanism with configurable chunk size and overlap, provide a CLI command to chunk and display any text file, and verify all edge cases using GoogleTest integrated into CMake.

## What was built (plain English)
1. **`Chunk` Data Structure**: A structure holding the chunk's ID, document ID, position (index in sequence), and text content.
2. **`chunkByWords` Function**: Tokenizes input text into individual words, slides a window of `chunkSize` words advancing by `(chunkSize - overlap)` words each step, and produces chunks. It safely clamps `overlap` if it is greater than or equal to `chunkSize` to avoid infinite loops, and handles empty inputs cleanly.
3. **CLI `raglite chunk <file> [chunkSize] [overlap]`**: Loads a file, chunks it with default or custom sizes, and displays each chunk with its metadata and text.
4. **GoogleTest Unit Tests**: Added unit tests covering:
   - Empty text / whitespace-only text.
   - Text shorter than one chunk.
   - Overlap larger than or equal to chunk size.
   - Normal case verifying exact chunk boundaries, positions, and content.
5. **CMake Test Integration**: Integrated `find_package(GTest REQUIRED)` and `gtest_discover_tests()` to enable running tests via `ctest`.

## Files created / changed
- `include/chunk.h`: Declares `struct Chunk` and `chunkByWords`.
- `src/chunk.cpp`: Implements word extraction, sliding window chunking, and boundary checks.
- `src/main.cpp`: Adds the `raglite chunk` CLI subcommand.
- `tests/test_chunk.cpp`: Unit test suite using GoogleTest.
- `CMakeLists.txt`: Adds `src/chunk.cpp` to target `raglite`, configures `raglite_tests` with GoogleTest and CTest.
- `docs/steps/STEP-03-chunking.md`: This step record.

## Key concepts learned
- **Chunking and Windowing**: In LLM / RAG architectures, documents are too large to fit into embedding models or context windows as single blocks. Splitting into manageable chunks is essential.
- **Chunk Overlap**: Overlap repeats trailing words from one chunk at the start of the next chunk. This prevents sentences and context from being severed abruptly at chunk boundaries, ensuring that search queries matching boundary transitions can still retrieve relevant context.
- **Unit Testing with GoogleTest & CTest**: GoogleTest (`TEST(TestSuite, TestName)`) tests specific code paths, and `ctest` runs discovered test executables as part of the standard CMake workflow.

## How to build and run
1. Configure and build:
   ```bash
   cmake -B build -S .
   cmake --build build
   ```
2. Run unit tests:
   ```bash
   ctest --test-dir build --output-on-failure
   ```
   Or run the test executable directly:
   ```bash
   ./build/raglite_tests
   ```
3. Run the chunker CLI command on a file:
   ```bash
   ./build/raglite chunk data/corpus/gittutorial.txt 50 10
   ```

## Expected output
Running `ctest --test-dir build --output-on-failure`:
```text
Test project .../raglite/build
    Start 1: ChunkTest.EmptyTextProducesZeroChunks
1/4 Test #1: ChunkTest.EmptyTextProducesZeroChunks ......................   Passed    0.00 sec
    Start 2: ChunkTest.TextShorterThanChunkSizeProducesOneChunk
2/4 Test #2: ChunkTest.TextShorterThanChunkSizeProducesOneChunk .........   Passed    0.00 sec
    Start 3: ChunkTest.OverlapLargerThanOrEqualChunkSizeSafelyHandled
3/4 Test #3: ChunkTest.OverlapLargerThanOrEqualChunkSizeSafelyHandled ...   Passed    0.00 sec
    Start 4: ChunkTest.NormalCaseWithOverlap
4/4 Test #4: ChunkTest.NormalCaseWithOverlap ............................   Passed    0.00 sec

100% tests passed out of 4
```

Running `./build/raglite chunk data/corpus/gittutorial.txt 50 10`:
```text
File: data/corpus/gittutorial.txt
Total chunks: 106 (chunkSize: 50, overlap: 10)
----------------------------------------
[Chunk 0 | Pos 0 | Words: 50]
gittutorial(7) ============== NAME ---- gittutorial - Introduction to Git for beginners ...
----------------------------------------
[Chunk 1 | Pos 1 | Words: 50]
your project has changed over time, and much more. This tutorial explains ...
----------------------------------------
...
```

## Decisions made and why
- **Overlap clamping**: If a user supplies `overlap >= chunkSize`, the step size `(chunkSize - overlap)` would be $\le 0$, which would cause an infinite loop. We clamp `overlap` to `chunkSize - 1` so the window always moves forward by at least 1 word.
- **`GTest::gtest_main`**: Linked against `gtest_main` so GoogleTest provides the standard test runner entry point (`main()`) automatically without needing boilerplate in the test source.

## Problems hit and how they were fixed
- Handled potential infinite loop if `start + step_size` didn't terminate when remaining words were already fully consumed in the current chunk. Added a break condition when `start + count >= words.size()`.

## My questions and the answers (short)
- None.

## Git: branch, commits, PR link
- User manages git operations manually.

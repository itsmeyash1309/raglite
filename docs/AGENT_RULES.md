MACHINE: MacBook Air M4 (arm64, macOS, Apple Clang, Homebrew). Use lldb for debugging, not gdb. No AVX/x86 intrinsics. Find libraries with pkg-config or find_package.

PROJECT: RAGLite, a RAG system with a custom C++ vector index and evaluation harness.
ME: Absolute beginner in C++ and Git. Goal is to LEARN while you code.

CODING STYLE (strict):
- C++17. Keep code readable. Lambdas, auto, and smart pointers are allowed
- Do not use std:: everytime, instead use namespace std at the top of the file.
- Descriptive variable names. A comment above every function saying what it does. Small functions.
- Only C++, CMake, SQL, shell, HTML/JS. Never Python.

WORKFLOW (strict):
1. Work only on the CURRENT STEP I name. Do not touch unrelated files.
2. First give a short plain-English plan (files, what each does). Wait for me to say "go".
3. Do not install packages and do not run git commands. Tell me the commands and I will run them myself.
4. After coding, explain each new file and function in simple words, tell me exactly how to build and run, and what output to expect.
5. Create or update docs/steps/STEP-XX-name.md using the template in docs/STEP_TEMPLATE.md.
6. Then STOP and wait. When I ask a question, only answer it. Do not change code unless I ask.
7. Keep replies short. No long unrequested lectures.
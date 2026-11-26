#pragma once

#include <string>
#include <vector>

using namespace std;

// Represents a text chunk extracted from a document.
struct Chunk {
    int id;
    int documentId;
    int position;
    string text;
};

// Splits a text string into word chunks with a specified chunk size and overlap.
// If overlap >= chunkSize, overlap is clamped to chunkSize - 1 to prevent infinite loops.
vector<Chunk> chunkByWords(const string& text, int chunkSize, int overlap, int documentId = 0);

#include "chunk.h"

#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Extracts whitespace-separated words from raw text.
static vector<string> extract_words(const string& text) {
    vector<string> words;
    istringstream stream(text);
    string word;
    while (stream >> word) {
        words.push_back(word);
    }
    return words;
}

// Joins a subrange of words with single spaces into a chunk string.
static string join_words(const vector<string>& words, size_t start_index, size_t count) {
    string result = "";
    for (size_t i = 0; i < count; ++i) {
        if (i > 0) {
            result += " ";
        }
        result += words[start_index + i];
    }
    return result;
}

// Splits the input text into a list of Chunks using sliding word windows.
vector<Chunk> chunkByWords(const string& text, int chunkSize, int overlap, int documentId) {
    vector<Chunk> chunks;

    if (chunkSize <= 0) {
        return chunks;
    }

    vector<string> words = extract_words(text);
    if (words.empty()) {
        return chunks;
    }

    // Guard against negative overlap or overlap >= chunkSize
    int safe_overlap = max(0, overlap);
    if (safe_overlap >= chunkSize) {
        safe_overlap = chunkSize - 1;
    }

    int step_size = chunkSize - safe_overlap;
    int chunk_id = 0;
    int position = 0;

    for (size_t start = 0; start < words.size(); start += step_size) {
        size_t count = min(static_cast<size_t>(chunkSize), words.size() - start);
        string chunk_text = join_words(words, start, count);

        chunks.push_back(Chunk{
            chunk_id++,
            documentId,
            position++,
            chunk_text
        });

        // If the remaining words were already covered in this chunk, stop
        if (start + count >= words.size()) {
            break;
        }
    }

    return chunks;
}

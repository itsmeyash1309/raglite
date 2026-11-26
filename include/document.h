#pragma once

#include <string>
#include <vector>

using namespace std;

// Represents a loaded text document with an ID, source path, and file contents.
struct Document {
    int id;
    string path;
    string text;
};

// Reads the entire contents of a file at the given path into a string.
string read_file_content(const string& file_path);

// Counts the number of whitespace-delimited words in the provided text.
size_t count_words(const string& text);

// Recursively walks the specified folder and loads all .md and .txt files.
vector<Document> load_documents(const string& folder_path);

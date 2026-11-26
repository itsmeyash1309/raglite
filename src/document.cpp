#include "../include/document.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;
namespace fs = std::filesystem;

// Reads the entire contents of a file at the given path into a string.
string read_file_content(const string &file_path) {
  ifstream input_file(file_path);
  if (!input_file.is_open()) {
    cerr << "Warning: Could not open file: " << file_path << endl;
    return "";
  }
  stringstream buffer;
  buffer << input_file.rdbuf();
  return buffer.str();
}

// Counts the number of whitespace-delimited words in the provided text.
size_t count_words(const string &text) {
  stringstream stream(text);
  string word;
  size_t word_count = 0;
  while (stream >> word) {
    word_count++;
  }
  return word_count;
}

// Recursively walks the specified folder and loads all .md and .txt files.
vector<Document> load_documents(const string &folder_path) {
  vector<Document> documents;

  if (!fs::exists(folder_path) || !fs::is_directory(folder_path)) {
    cerr << "Error: Directory does not exist: " << folder_path << endl;
    return documents;
  }

  // Collect all matching file paths first so we can sort them deterministically
  vector<string> file_paths;
  for (const auto &entry : fs::recursive_directory_iterator(folder_path)) {
    if (entry.is_regular_file()) {
      string extension = entry.path().extension().string();
      transform(extension.begin(), extension.end(), extension.begin(),
                ::tolower);

      if (extension == ".md" || extension == ".txt") {
        file_paths.push_back(entry.path().string());
      }
    }
  }

  sort(file_paths.begin(), file_paths.end());

  int current_id = 1;
  for (const auto &path : file_paths) {
    string content = read_file_content(path);
    documents.push_back({current_id++, path, content});
  }

  return documents;
}

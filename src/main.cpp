#include "document.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Displays the CLI usage help message.
void print_usage() {
    cout << "Usage: raglite stats <corpus-folder-path>" << endl;
}

// Prints statistics about the loaded documents: count, total words, and the largest document.
void print_corpus_stats(const string& corpus_path) {
    vector<Document> documents = load_documents(corpus_path);

    if (documents.empty()) {
        cout << "No documents found in: " << corpus_path << endl;
        return;
    }

    size_t total_words = 0;
    size_t max_words = 0;
    string largest_document_path = "";

    for (const auto& doc : documents) {
        size_t doc_words = count_words(doc.text);
        total_words += doc_words;
        if (doc_words > max_words) {
            max_words = doc_words;
            largest_document_path = doc.path;
        }
    }

    cout << "=== Corpus Statistics ===" << endl;
    cout << "Number of documents: " << documents.size() << endl;
    cout << "Total word count:    " << total_words << endl;
    cout << "Largest document:    " << largest_document_path << " (" << max_words << " words)" << endl;
}

// Entry point for the RAGLite application.
// Dispatches commands based on command line arguments.
int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    string command = argv[1];

    if (command == "stats") {
        if (argc < 3) {
            cerr << "Error: Missing folder path for 'stats' command." << endl;
            print_usage();
            return 1;
        }
        string folder_path = argv[2];
        print_corpus_stats(folder_path);
        return 0;
    }

    cerr << "Unknown command: " << command << endl;
    print_usage();
    return 1;
}

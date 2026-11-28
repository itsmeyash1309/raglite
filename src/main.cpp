#include "document.h"
#include "chunk.h"
#include "db.h"

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// Displays the CLI usage help message.
void print_usage() {
    cout << "Usage:" << endl;
    cout << "  raglite stats <corpus-folder-path>" << endl;
    cout << "  raglite chunk <file-path> [chunk-size] [overlap]" << endl;
    cout << "  raglite ingest <corpus-folder-path> [chunk-size] [overlap]" << endl;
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

// Reads a file, splits its content into word chunks, and prints the result.
void print_file_chunks(const string& file_path, int chunk_size, int overlap) {
    string content = read_file_content(file_path);
    if (content.empty()) {
        cout << "File is empty or could not be read: " << file_path << endl;
        return;
    }

    vector<Chunk> chunks = chunkByWords(content, chunk_size, overlap, 1);

    cout << "File: " << file_path << endl;
    cout << "Total chunks: " << chunks.size() << " (chunkSize: " << chunk_size << ", overlap: " << overlap << ")" << endl;
    cout << "----------------------------------------" << endl;

    for (const auto& chunk : chunks) {
        size_t words = count_words(chunk.text);
        cout << "[Chunk " << chunk.id << " | Pos " << chunk.position << " | Words: " << words << "]" << endl;
        cout << chunk.text << endl;
        cout << "----------------------------------------" << endl;
    }
}

// Reads, chunks, and persists all documents from a folder into PostgreSQL.
void ingest_corpus(const string& corpus_path, int chunk_size = 100, int overlap = 20) {
    string db_url = get_database_url();
    cout << "Connecting to database at: " << db_url << endl;
    auto connection = connect_database(db_url);
    if (!connection) {
        cerr << "Failed to connect to database. Make sure PostgreSQL is running." << endl;
        return;
    }

    vector<Document> documents = load_documents(corpus_path);
    if (documents.empty()) {
        cout << "No documents found to ingest in: " << corpus_path << endl;
        return;
    }

    cout << "Loaded " << documents.size() << " documents from " << corpus_path << ". Ingesting into database..." << endl;

    try {
        pqxx::work transaction(*connection);

        int total_chunks = 0;
        for (const auto& doc : documents) {
            string title = fs::path(doc.path).filename().string();
            int document_id = insert_document(transaction, doc.path, title);

            // Remove any old chunks for this document to keep re-ingesting clean
            transaction.exec("DELETE FROM chunks WHERE document_id = $1;", pqxx::params{document_id});

            vector<Chunk> chunks = chunkByWords(doc.text, chunk_size, overlap, document_id);
            for (const auto& chunk : chunks) {
                insert_chunk(transaction, document_id, chunk.position, chunk.text);
            }
            total_chunks += static_cast<int>(chunks.size());
        }

        transaction.commit();

        cout << "Ingestion complete!" << endl;
        cout << "  Documents in DB: " << count_documents(*connection) << endl;
        cout << "  Chunks in DB:    " << count_chunks(*connection) << endl;
    } catch (const exception& error) {
        cerr << "Error during ingestion: " << error.what() << endl;
    }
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

    if (command == "chunk") {
        if (argc < 3) {
            cerr << "Error: Missing file path for 'chunk' command." << endl;
            print_usage();
            return 1;
        }
        string file_path = argv[2];
        int chunk_size = 100;
        int overlap = 20;

        if (argc >= 4) {
            chunk_size = stoi(argv[3]);
        }
        if (argc >= 5) {
            overlap = stoi(argv[4]);
        }

        print_file_chunks(file_path, chunk_size, overlap);
        return 0;
    }

    if (command == "ingest") {
        if (argc < 3) {
            cerr << "Error: Missing corpus path for 'ingest' command." << endl;
            print_usage();
            return 1;
        }
        string corpus_path = argv[2];
        int chunk_size = 100;
        int overlap = 20;

        if (argc >= 4) {
            chunk_size = stoi(argv[3]);
        }
        if (argc >= 5) {
            overlap = stoi(argv[4]);
        }

        ingest_corpus(corpus_path, chunk_size, overlap);
        return 0;
    }

    cerr << "Unknown command: " << command << endl;
    print_usage();
    return 1;
}

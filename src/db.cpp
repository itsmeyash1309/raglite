#include "../include/db.h"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Retrieves the database connection URL from the DATABASE_URL environment variable,
// or returns a default local connection string if the variable is not set.
string get_database_url() {
    const char* env_url = getenv("DATABASE_URL");
    if (env_url != nullptr && string(env_url).length() > 0) {
        return string(env_url);
    }
    return "postgresql://postgres:postgres@localhost:5432/raglite";
}

// Connects to the PostgreSQL database using the provided connection string.
unique_ptr<pqxx::connection> connect_database(const string& connection_url) {
    try {
        auto connection = make_unique<pqxx::connection>(connection_url);
        if (connection->is_open()) {
            return connection;
        }
    } catch (const exception& error) {
        cerr << "Database connection error: " << error.what() << endl;
    }
    return nullptr;
}

// Inserts a document into the documents table and returns its database-generated ID.
// If the document path already exists, updates the title and returns the existing document's ID.
int insert_document(pqxx::work& transaction, const string& path, const string& title) {
    string query = "INSERT INTO documents (path, title) VALUES ($1, $2) "
                   "ON CONFLICT (path) DO UPDATE SET title = EXCLUDED.title "
                   "RETURNING id;";
    pqxx::result result = transaction.exec(query, pqxx::params{path, title});
    return result[0][0].as<int>();
}

// Inserts a chunk of text associated with a document into the chunks table.
void insert_chunk(pqxx::work& transaction, int document_id, int position, const string& text) {
    string query = "INSERT INTO chunks (document_id, position, text) VALUES ($1, $2, $3);";
    transaction.exec(query, pqxx::params{document_id, position, text});
}

// Returns the total number of rows currently stored in the documents table.
long long count_documents(pqxx::connection& connection) {
    pqxx::work transaction(connection);
    pqxx::row row = transaction.exec("SELECT COUNT(*) FROM documents;").one_row();
    transaction.commit();
    return row[0].as<long long>();
}

// Returns the total number of rows currently stored in the chunks table.
long long count_chunks(pqxx::connection& connection) {
    pqxx::work transaction(connection);
    pqxx::row row = transaction.exec("SELECT COUNT(*) FROM chunks;").one_row();
    transaction.commit();
    return row[0].as<long long>();
}

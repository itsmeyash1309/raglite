#pragma once

#include <memory>
#include <string>
#include <vector>
#include <pqxx/pqxx>

using namespace std;

// Retrieves the database connection URL from the DATABASE_URL environment variable,
// or returns a default local connection string if the variable is not set.
string get_database_url();

// Connects to the PostgreSQL database using the provided connection string.
unique_ptr<pqxx::connection> connect_database(const string& connection_url);

// Inserts a document into the documents table and returns its database-generated ID.
// If the document path already exists, updates the title and returns the existing document's ID.
int insert_document(pqxx::work& transaction, const string& path, const string& title);

// Inserts a chunk of text associated with a document into the chunks table.
void insert_chunk(pqxx::work& transaction, int document_id, int position, const string& text);

// Returns the total number of rows currently stored in the documents table.
long long count_documents(pqxx::connection& connection);

// Returns the total number of rows currently stored in the chunks table.
long long count_chunks(pqxx::connection& connection);

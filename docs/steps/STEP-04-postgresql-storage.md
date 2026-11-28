# STEP 04: PostgreSQL Storage

## Goal
Set up a containerized PostgreSQL 16 database, define schema migrations for documents and text chunks, implement database connection and persistence utilities using `libpqxx`, and add an `ingest` CLI command to load, chunk, and persist an entire corpus into the database.

## What was built (plain English)
1. **Docker Compose Setup (`docker-compose.yml`)**: Spins up PostgreSQL 16 with port `5432` mapped, credentials configured, a named volume for persistent storage across container restarts, and automounts the migrations folder into `/docker-entrypoint-initdb.d`.
2. **Schema Migration (`db/migrations/001_init.sql`)**: Creates the `documents` table (storing file path, title, and creation timestamp) and the `chunks` table (storing parent document reference, position index, and chunk text) with cascading deletion.
3. **Database Access Layer (`include/db.h`, `src/db.cpp`)**: Uses `libpqxx` to:
   - Read the connection string from `DATABASE_URL` (falling back to a default localhost URL).
   - Establish a secure database connection.
   - Insert documents (`ON CONFLICT (path) DO UPDATE`) returning the generated ID.
   - Insert associated chunks with parameterized queries.
   - Count rows in both tables.
4. **CLI `raglite ingest <corpus-folder-path>`**: Reads all documents in a directory, chunks them, stores documents and chunks in a single transaction, and prints database counts upon completion.

## Files created / changed
- `docker-compose.yml`: PostgreSQL 16 container definition with volume and migration mounts.
- `db/migrations/001_init.sql`: SQL DDL defining `documents` and `chunks` tables.
- `include/db.h`: Database function declarations.
- `src/db.cpp`: Database function implementations using `libpqxx`.
- `src/main.cpp`: Added `ingest_corpus` and the `raglite ingest` CLI subcommand.
- `CMakeLists.txt`: Added keg-only `libpq` search paths on macOS, updated standard to C++20 (required by `libpqxx` 8.x), and added `src/db.cpp`.
- `docs/steps/STEP-04-postgresql-storage.md`: This documentation record.

## Key concepts learned
- **Docker Compose & Persistent Volumes**: Named volumes guarantee that database records persist even if the container stops or is removed. Mounting SQL files to `/docker-entrypoint-initdb.d` automatically runs schema migrations on the first container initialization.
- **Foreign Keys and Cascading Deletion (`ON DELETE CASCADE`)**: Linking `chunks.document_id` to `documents.id` ensures referential integrity. Deleting a document automatically cleans up all of its associated chunks.
- **Parameterized SQL Queries**: Passing parameters using `$1, $2, ...` through `libpqxx` (`pqxx::params{...}`) ensures values are safely escaped, completely preventing SQL injection vulnerabilities.
- **Transactions (`pqxx::work`)**: Wrapping multiple database operations inside a single transaction guarantees atomicity (either all documents and chunks are written or none are, preventing partial or corrupted data).

## How to build and run
1. Start the PostgreSQL container:
   ```bash
   docker compose up -d
   ```
2. Build the project:
   ```bash
   cmake -B build -S .
   cmake --build build
   ```
3. Run the ingestion command on the sample corpus:
   ```bash
   ./build/raglite ingest data/corpus
   ```
4. Verify the stored data inside the container using `psql`:
   ```bash
   docker exec -it raglite-postgres psql -U postgres -d raglite
   ```
   Inside `psql`:
   ```sql
   SELECT id, path, title, created_at FROM documents;
   SELECT id, document_id, position, substr(text, 1, 40) AS preview FROM chunks LIMIT 5;
   \q
   ```

## Expected output
1. Running `docker compose up -d`:
   ```text
   [+] Running 2/2
    ✔ Network raglite_default  Created
    ✔ Container raglite-postgres  Started
   ```
2. Running `./build/raglite ingest data/corpus`:
   ```text
   Connecting to database at: postgresql://postgres:postgres@localhost:5432/raglite
   Loaded 3 documents from data/corpus. Ingesting into database...
   Ingestion complete!
     Documents in DB: 3
     Chunks in DB:    162
   ```

## Decisions made and why
- **`ON CONFLICT (path) DO UPDATE`**: Makes corpus ingestion idempotent. Re-running `raglite ingest` updates existing documents and cleans previous chunks instead of crashing on duplicate unique constraint violations.
- **C++20 in CMake**: Upstream `libpqxx` 8.0.2 installed via Homebrew uses C++20 features (`std::source_location`, `std::ranges`, and concepts). Setting `CMAKE_CXX_STANDARD 20` enables clean compilation with Apple Clang without compiler warnings.
- **Single Transaction for Ingestion**: Ingesting all documents within one transaction significantly increases ingestion speed and guarantees all-or-nothing database consistency.

## Problems hit and how they were fixed
- **`libpq.pc` keg-only on Homebrew**: Homebrew installs `libpq` as keg-only to avoid conflicting with system binaries, causing `pkg-config` to fail finding `libpq.pc`. Added Homebrew's `/opt/homebrew/opt/libpq/lib/pkgconfig` to `PKG_CONFIG_PATH` directly in `CMakeLists.txt`.
- **`libpqxx` 8 Deprecation Warnings**: Replaced deprecated `exec_params` and `exec1` with the modern `exec(query, pqxx::params{...})` and `exec(...).one_row()`.

## My questions and the answers (short)
- *How does libpqxx prevent SQL injection?*
  By separating the SQL query template (`$1`, `$2`) from the input parameters using binary or escaped parameter binding through `pqxx::params`.
- *Why mount into `/docker-entrypoint-initdb.d`?*
  PostgreSQL's official Docker image automatically executes any `.sql` or `.sh` script in that directory when the database cluster is first created.

## Git: branch, commits, PR link
- Recommended branch: `step-04-postgresql-storage`

#pragma once

#include <database/engine.hpp>

#include <database/statement.hpp>

#include <memory>
#include <string>
#include <tuple>
#include <set>

#include <biboumi.h>

#ifdef SQLITE3_FOUND

#include <sqlite3.h>

class Sqlite3Engine: public DatabaseEngine
{
 public:
  Sqlite3Engine(sqlite3* db);

  ~Sqlite3Engine();

  static std::unique_ptr<DatabaseEngine> open(const std::string& string);

  std::set<std::string> get_all_columns_from_table(const std::string& table_name) override final;
  std::tuple<bool, std::string> raw_exec(const std::string& query) override final;
  std::unique_ptr<Statement> prepare(const std::string& query) override;
  void extract_last_insert_rowid(Statement& statement) override;
  std::string id_column_type() override;
  DatabaseType get_type() override final;

private:
  sqlite3* const db;
  constexpr static const char *const startup_commands[3] = {
      // Wait for a maximum of 5 seconds if a write is busy
      "PRAGMA busy_timeout = 5000",
      // Reduce disk syncs
      // >When synchronous is NORMAL (1), the SQLite database engine will still
      // >sync at the most critical moments
      // https://sqlite.org/pragma.html#pragma_synchronous
      "PRAGMA synchronous = NORMAL",
      // Run PRAGMA command early to analyze all tables, as recommended by
      // sqlite
      // >Applications that use long-lived database connections should run
      // >"PRAGMA optimize=0x10002;" when the connection is first opened
      // https://sqlite.org/lang_analyze.html
      "PRAGMA optimize=0x10002",
  };
  constexpr static std::string valid_sqlite_journal_modes[6] = {
      "DELETE", "TRUNCATE", "PERSIST", "MEMORY", "WAL", "OFF",
  };
  static bool is_valid_sqlite_journal_mode(std::string &sqlite_journal_mode);
};

#else

using namespace std::string_literals;

class Sqlite3Engine
{
public:
  static std::unique_ptr<DatabaseEngine> open(const std::string& string)
  {
    throw std::runtime_error("Cannot open sqlite3 database "s + string + ": biboumi is not compiled with sqlite3 lib.");
    return {};
  }
};

#endif

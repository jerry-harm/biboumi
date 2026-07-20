#include "biboumi.h"
#include <config/config.hpp>
#include <logger/logger.hpp>
#include <scheduler/scheduler.hpp>
#include <utils/parse_duration.hpp>
#include <utils/timed_events.hpp>

#ifdef USE_DATABASE
#include <database/database_type.hpp>
#include <database/database.hpp>
#endif

static const std::unordered_map<
    std::string, std::pair<std::chrono::seconds, std::function<void()>>>
    events = {
#ifdef USE_DATABASE
        {"cleanup_old_messages",
         {std::chrono::seconds(10min), &Scheduler::cleanup_old_messages}},
        {"optimize_db",
         {std::chrono::seconds(24h), &Scheduler::optimize_db}},
#endif // USE_DATABASE
};

void Scheduler::start_scheduler() {
  for (const auto &job : events) {
    const std::string name = job.first;
    const std::chrono::seconds interval = job.second.first;
    const std::function<void()> job_function = job.second.second;
    // Run it once at startup
    job_function();
    // Then every interval
    TimedEventsManager::instance().add_event(
        TimedEvent(interval, job_function, name));
  }
}

void Scheduler::stop_scheduler() {
  for (const auto &job : events) {
    const std::string name = job.first;
    TimedEventsManager::instance().cancel(name);
  }
}

#ifdef USE_DATABASE
void Scheduler::cleanup_old_messages() {
  // Get the config value
  const std::string archive_expires_after =
      Config::get("archive_expires_after", "0");
  const std::optional<long> seconds =
      utils::parse_duration(archive_expires_after);
  // If it's actually set and relevant, start cleanup
  if (seconds.has_value() && seconds.value() != 0) {
    // Calculate age of messages to be deleted
    log_debug("[cleanup_old_messages] Deleting messages older than ",
              archive_expires_after, " (", seconds.value(), " seconds)");

    // Convert the config value to a duration
    const auto duration = std::chrono::duration<long>(seconds.value());
    // Get timestamp now relative to unix epoch
    const auto now = std::chrono::system_clock::now();
    // Older than this get deleted
    const auto ago = now - duration;
    // Convert to seconds since epoch
    const auto since_epoch = std::chrono::duration_cast<std::chrono::seconds>(
        ago.time_since_epoch());
    Database::delete_old_muclines(since_epoch.count());
  } else
    log_debug("[cleanup_old_messages] Not deleting anything. "
              "archive_expires_after is ",
              archive_expires_after);
}

void Scheduler::optimize_db() {
  log_debug("[optimize_db] Starting. Type: ", (int)Database::db->get_type());
  switch (Database::db->get_type()) {
# ifdef SQLITE3_FOUND
  case DatabaseType::sqlite3: {
    log_debug("[optimize_db] Optimizing Sqlite database");
    // Run PRAGMA optimize periodically, as recommended by sqlite
    // https://sqlite.org/lang_analyze.html#automatically_running_analyze
    auto [success, err_msg] = Database::db->raw_exec("PRAGMA optimize");
    if (!success) {
      log_error("[optimize_db] Failed optimizing Sqlite database: ", err_msg);
    }
    break;
  }
# endif // SQLITE3_FOUND
# ifdef PQ_FOUND
  case DatabaseType::postgresql: {
    log_debug("[optimize_db] Optimizing PostgreSQL database");
    // Run VACUUM and ANALYZE periodically
    // https://www.postgresql.org/docs/current/sql-vacuum.html
    // https://www.postgresql.org/docs/current/sql-analyze.html
    auto [success, err_msg] = Database::db->raw_exec("VACUUM ANALYZE");
    if (!success) {
      log_error("[optimize_db] Failed optimizing PostgreSQL database: ",
                err_msg);
    }
    break;
  }
# endif // PQ_FOUND
  case DatabaseType::none:
  default:
    break;
  }
}
#endif // USE_DATABASE

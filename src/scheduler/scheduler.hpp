#pragma once

class Scheduler {
public:
  static void start_scheduler();
  static void stop_scheduler();

  // Jobs
  static void cleanup_old_messages();
  static void optimize_db();
};

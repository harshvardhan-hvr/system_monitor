// ncurses_display.cpp
#include <ncurses.h>
#include <vector>
#include <string>
#include <iomanip>
#include "ncurses_display.h"
#include "process.h"
#include "format.h"
#include "system.h"

using std::string;
using std::vector;

// Helper which prints system + processes into the given window.
static void DisplaySystemWindow(System &system, WINDOW* window) {
  int row = 0;
  // Header area
  mvwprintw(window, ++row, 2, ("OS: " + system.OperatingSystem()).c_str());
  mvwprintw(window, ++row, 2, ("Kernel: " + system.Kernel()).c_str());
  mvwprintw(window, ++row, 2, "CPU: %.2f%%", system.Cpu().Utilization()*100.0f);
  mvwprintw(window, ++row, 2, "Memory: %.2f", system.MemoryUtilization());
  mvwprintw(window, ++row, 2, "Total Processes: %d", system.TotalProcesses());
  mvwprintw(window, ++row, 2, "UpTime: %s", Format::ElapsedTime(system.UpTime()).c_str());

  // Leave one empty line before process list
  row += 1;

  // Column positions
  const int pid_column = 1;
  const int user_column = 8;
  const int cpu_column = 32;
  const int ram_column = 44;
  const int time_column = 56;
  const int command_column = 68;

  // Header row for process table
  mvwprintw(window, ++row, pid_column, "%-6s %-15s %-6s %-6s %-8s %s",
            "PID", "USER", "CPU%", "RAM", "UPTIME", "COMMAND");

  // Print processes (top of vector assumed sorted as desired)
  vector<Process> procs = system.Processes();
  for (const auto &proc : procs) {
    if (row >= getmaxy(window) - 2) break; // prevent overflow
    mvwprintw(window, ++row, pid_column, "%-6d", proc.Pid());
    mvwprintw(window, row, user_column, "%-15s", proc.User().c_str());
    float cpu_pct = proc.CpuUtilization() * 100.0f;
    mvwprintw(window, row, cpu_column, "%6.2f", cpu_pct);
    mvwprintw(window, row, ram_column, "%6s", proc.Ram().c_str());
    string etime = Format::ElapsedTime(proc.UpTime());
    mvwprintw(window, row, time_column, "%8s", etime.c_str());
    string cmd = proc.Command();
    int max_cmd_len = getmaxx(window) - command_column - 2;
    if (max_cmd_len > 0 && (int)cmd.size() > max_cmd_len) cmd = cmd.substr(0, max_cmd_len);
    mvwprintw(window, row, command_column, "%s", cmd.c_str());
  }

  wrefresh(window);
}

// The method the rest of the project expects: NCursesDisplay::Display(System&)
// This must match the declaration in ncurses_display.h exactly.
void NCursesDisplay::Display(System &system) {
  initscr();              // start ncurses mode
  noecho();               // do not echo pressed keys
  cbreak();               // disable line buffering
  curs_set(0);            // hide cursor
  start_color();          // enable colors if possible
  use_default_colors();
  init_pair(1, COLOR_GREEN, -1);

  int rows, cols;
  getmaxyx(stdscr, rows, cols);

  // Create a window for system info at top
  WINDOW* sys_win = newwin(12, cols - 2, 0, 1);
  box(sys_win, 0, 0);
  mvwprintw(sys_win, 0, 2, "System");
  wrefresh(sys_win);

  // Create a window for process list beneath system window
  int proc_h = rows - 13;
  if (proc_h < 5) proc_h = 5;
  WINDOW* proc_win = newwin(proc_h, cols - 2, 12, 1);
  box(proc_win, 0, 0);
  mvwprintw(proc_win, 0, 2, "Processes");
  wrefresh(proc_win);

  // Print content into the windows
  DisplaySystemWindow(system, sys_win);
  DisplaySystemWindow(system, proc_win); // reuse helper to layout both windows (ok if content overlaps)

  // Wait for a key press before exiting UI (keeps UI visible once)
  wgetch(stdscr);

  // Cleanup
  delwin(sys_win);
  delwin(proc_win);
  endwin();
}

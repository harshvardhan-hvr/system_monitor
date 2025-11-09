// system.cpp
#include <unistd.h>
#include <cstddef>
#include <set>
#include <string>
#include <vector>
#include <algorithm>

#include "linux_parser.h"
#include "process.h"
#include "processor.h"
#include "system.h"

using std::set;
using std::size_t;
using std::string;
using std::vector;

// Return reference to the system's Processor object
Processor& System::Cpu() {
  return cpu_;
}

// Return memory utilization as float
float System::MemoryUtilization() {
  return LinuxParser::MemoryUtilization();
}

// Return OS pretty name
std::string System::OperatingSystem() {
  return LinuxParser::OperatingSystem();
}

// Return kernel version string
std::string System::Kernel() {
  return LinuxParser::Kernel();
}

// Return a vector of Process objects representing current processes.
// Note: returns by value (header declares value). Vector is sorted descending by CPU.
std::vector<Process> System::Processes() {
  std::vector<int> pids = LinuxParser::Pids();
  std::vector<Process> processes;
  processes.reserve(pids.size());
  for (int pid : pids) {
    processes.emplace_back(Process(pid));
  }
  // Sort descending by CPU utilization
  std::sort(processes.begin(), processes.end());
  return processes;
}

// Returns the number of processes actively running on the system
int System::RunningProcesses() {
  return LinuxParser::RunningProcesses();
}

// Returns the total number of processes on the system
int System::TotalProcesses() {
  return LinuxParser::TotalProcesses();
}

// Returns the number of seconds since the system started running
long int System::UpTime() {
  return LinuxParser::UpTime();
}


// process.cpp
#include "process.h"

#include <unistd.h>
#include <string>
#include "linux_parser.h"
#include "format.h"

using std::string;

// Constructor
Process::Process(int pid) { pid_ = pid; }

// Return PID
int Process::Pid() const { return pid_; }

// Return user name associated with this process
string Process::User() {
  if (user_.empty()) user_ = LinuxParser::User(pid_);
  return user_;
}

// Return the command that started this process
string Process::Command() {
  if (command_.empty()) command_ = LinuxParser::Command(pid_);
  return command_;
}

// Return CPU utilization for this process
float Process::CpuUtilization() const {
  long active = LinuxParser::ActiveJiffies(pid_);
  long uptime = LinuxParser::UpTime(pid_);
  long hertz = sysconf(_SC_CLK_TCK);

  if (uptime > 0 && hertz > 0) {
    float seconds = static_cast<float>(active) / static_cast<float>(hertz);
    return seconds / static_cast<float>(uptime);
  }
  return 0.0f;
}

// Return memory usage (in MB)
string Process::Ram() {
  if (ram_.empty()) ram_ = LinuxParser::Ram(pid_);
  return ram_;
}

// Return the age of this process (seconds since it started)
long Process::UpTime() const {
  return LinuxParser::UpTime(pid_);
}

// Compare processes by CPU utilization (descending order)
bool Process::operator<(Process const& a) const {
  return this->CpuUtilization() > a.CpuUtilization();
}


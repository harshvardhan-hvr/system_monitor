// process.cpp
#include "process.h"

#include <unistd.h>
#include <string>
#include "linux_parser.h"
#include "format.h"

using std::string;

Process::Process(int pid) { pid_ = pid; }

int Process::Pid() const { return pid_; }

string Process::User() {
  if (user_.empty()) user_ = LinuxParser::User(pid_);
  return user_;
}

string Process::Command() {
  if (command_.empty()) command_ = LinuxParser::Command(pid_);
  return command_;
}

float Process::CpuUtilization() {
  long active = LinuxParser::ActiveJiffies(pid_);
  long uptime = LinuxParser::UpTime(pid_);
  long hertz = sysconf(_SC_CLK_TCK);
  if (uptime > 0 && hertz > 0) {
    return float(active / (float)hertz) / float(uptime);
  }
  return 0.0f;
}

string Process::Ram() {
  if (ram_.empty()) ram_ = LinuxParser::Ram(pid_);
  return ram_;
}

long Process::UpTime() {
  return LinuxParser::UpTime(pid_);
}

bool Process::operator<(Process const& a) const {
  return this->CpuUtilization() > a.CpuUtilization();
}

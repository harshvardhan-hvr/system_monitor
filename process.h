// process.h
#pragma once
#include <string>

class Process {
 public:
  // Constructor — creates a process object with given PID
  explicit Process(int pid);

  // Accessors
  int Pid() const;                  // returns PID
  std::string User();               // returns username
  std::string Command();            // returns command used to start the process
  float CpuUtilization() const;     // returns CPU utilization (const-safe)
  std::string Ram();                // returns memory usage in MB
  long UpTime() const;              // returns process uptime (const-safe)

  // Compare processes by CPU utilization (for sorting)
  bool operator<(Process const& a) const;

 private:
  int pid_{0};
  std::string user_;
  std::string command_;
  std::string ram_;
};


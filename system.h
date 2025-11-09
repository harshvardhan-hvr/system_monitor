// system.h
#pragma once
#include <vector>
#include <string>
#include "processor.h"
#include "process.h"

class System {
 public:
  Processor& Cpu();
  float MemoryUtilization();
  std::string OperatingSystem();
  std::string Kernel();
  std::vector<Process> Processes();
  int TotalProcesses();
  int RunningProcesses();
  long UpTime();

 private:
  Processor cpu_;
};


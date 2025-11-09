// linux_parser.h
#pragma once
#include <string>
#include <vector>

namespace LinuxParser {
std::string OperatingSystem();
std::string Kernel();
std::vector<int> Pids();
float MemoryUtilization();
long UpTime();
long Jiffies();
long ActiveJiffies(int pid);
long ActiveJiffies();
long IdleJiffies();
std::vector<std::string> CpuUtilization();
int TotalProcesses();
int RunningProcesses();
std::string Command(int pid);
std::string Ram(int pid);
std::string Uid(int pid);
std::string User(int pid);
long UpTime(int pid);
} // namespace LinuxParser

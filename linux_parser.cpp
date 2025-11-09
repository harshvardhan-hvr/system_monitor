// linux_parser.cpp
#include "linux_parser.h"

#include <dirent.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using std::string;
using std::vector;
using std::ifstream;
using std::stof;
using std::stol;

// Paths
static const string kProcDirectory{"/proc/"};
static const string kCmdlineFilename{"/cmdline"};
static const string kStatusFilename{"/status"};
static const string kStatFilename{"/stat"};
static const string kUptimeFilename{"/uptime"};
static const string kMeminfoFilename{"/meminfo"};
static const string kOSPath{"/etc/os-release"};
static const string kVersionPath{"/proc/version"};

string LinuxParser::OperatingSystem() {
  string line;
  string key;
  string value;
  ifstream filestream(kOSPath);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::replace(line.begin(), line.end(), '=', ' ');
      std::istringstream linestream(line);
      linestream >> key >> std::ws;
      if (key == "PRETTY_NAME") {
        std::getline(linestream, value);
        if (!value.empty() && value.front() == '"') value.erase(0,1);
        if (!value.empty() && value.back() == '"') value.pop_back();
        return value;
      }
    }
  }
  return string();
}

string LinuxParser::Kernel() {
  string os, kernel, version;
  ifstream stream(kVersionPath);
  if (stream.is_open()) {
    stream >> os >> version >> kernel;
  }
  return kernel;
}

vector<int> LinuxParser::Pids() {
  vector<int> pids;
  DIR* directory = opendir(kProcDirectory.c_str());
  if (directory == nullptr) return pids;
  struct dirent* file;
  while ((file = readdir(directory)) != nullptr) {
    if (file->d_type == DT_DIR) {
      string filename(file->d_name);
      if (std::all_of(filename.begin(), filename.end(), isdigit)) {
        int pid = stoi(filename);
        pids.push_back(pid);
      }
    }
  }
  closedir(directory);
  return pids;
}

float LinuxParser::MemoryUtilization() {
  string line, key;
  long memTotal = 0, memFree = 0;
  ifstream filestream(kProcDirectory + kMeminfoFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      linestream >> key;
      if (key == "MemTotal:") linestream >> memTotal;
      else if (key == "MemFree:") linestream >> memFree;
      if (memTotal && memFree) break;
    }
  }
  if (memTotal == 0) return 0.0f;
  return float(memTotal - memFree) / float(memTotal);
}

long LinuxParser::UpTime() {
  string line;
  ifstream filestream(kProcDirectory + kUptimeFilename);
  if (filestream.is_open()) {
    std::getline(filestream, line);
    std::istringstream linestream(line);
    long uptime;
    linestream >> uptime;
    return uptime;
  }
  return 0;
}

long LinuxParser::Jiffies() {
  string line, cpu;
  ifstream stream(kProcDirectory + kStatFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> cpu;
    long value, total = 0;
    while (linestream >> value) total += value;
    return total;
  }
  return 0;
}

long LinuxParser::ActiveJiffies(int pid) {
  string line, token;
  ifstream stream(kProcDirectory + std::to_string(pid) + kStatFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    vector<string> vals;
    while (linestream >> token) vals.push_back(token);
    if (vals.size() >= 17) {
      long utime = stol(vals[13]);
      long stime = stol(vals[14]);
      long cutime = stol(vals[15]);
      long cstime = stol(vals[16]);
      return utime + stime + cutime + cstime;
    }
  }
  return 0;
}

long LinuxParser::ActiveJiffies() {
  string line, cpu;
  ifstream stream(kProcDirectory + kStatFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> cpu;
    long user, nice, system, idle, iowait, irq, softirq, steal;
    linestream >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
    return user + nice + system + irq + softirq + steal;
  }
  return 0;
}

long LinuxParser::IdleJiffies() {
  string line, cpu;
  ifstream stream(kProcDirectory + kStatFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> cpu;
    long user, nice, system, idle, iowait;
    linestream >> user >> nice >> system >> idle >> iowait;
    return idle + iowait;
  }
  return 0;
}

vector<string> LinuxParser::CpuUtilization() {
  string line, cpu;
  vector<string> values;
  ifstream stream(kProcDirectory + kStatFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> cpu;
    string val;
    while (linestream >> val) values.push_back(val);
  }
  return values;
}

int LinuxParser::TotalProcesses() {
  string line, key;
  int value;
  ifstream filestream(kProcDirectory + kStatFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      linestream >> key >> value;
      if (key == "processes") return value;
    }
  }
  return 0;
}

int LinuxParser::RunningProcesses() {
  string line, key;
  int value;
  ifstream filestream(kProcDirectory + kStatFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      linestream >> key >> value;
      if (key == "procs_running") return value;
    }
  }
  return 0;
}

string LinuxParser::Command(int pid) {
  string cmd;
  ifstream filestream(kProcDirectory + std::to_string(pid) + kCmdlineFilename);
  if (filestream.is_open()) {
    std::getline(filestream, cmd);
  }
  return cmd;
}

string LinuxParser::Ram(int pid) {
  string line, key, value;
  ifstream filestream(kProcDirectory + std::to_string(pid) + kStatusFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      linestream >> key >> value;
      if (key == "VmSize:" || key == "VmRSS:") {
        try {
          long kb = stol(value);
          return std::to_string(kb / 1024);
        } catch (...) {
          return value;
        }
      }
    }
  }
  return string();
}

string LinuxParser::Uid(int pid) {
  string line, key, value;
  ifstream filestream(kProcDirectory + std::to_string(pid) + kStatusFilename);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::istringstream linestream(line);
      linestream >> key >> value;
      if (key == "Uid:") return value;
    }
  }
  return string();
}

string LinuxParser::User(int pid) {
  string uid = Uid(pid);
  string line;
  ifstream passwd("/etc/passwd");
  if (passwd.is_open()) {
    while (std::getline(passwd, line)) {
      std::replace(line.begin(), line.end(), ':', ' ');
      std::istringstream linestream(line);
      string user, x, id;
      linestream >> user >> x >> id;
      if (id == uid) return user;
    }
  }
  return string();
}

long LinuxParser::UpTime(int pid) {
  string line, token;
  ifstream filestream(kProcDirectory + std::to_string(pid) + kStatFilename);
  if (filestream.is_open()) {
    std::getline(filestream, line);
    std::istringstream linestream(line);
    vector<string> vals;
    while (linestream >> token) vals.push_back(token);
    if (vals.size() > 21) {
      long starttime = stol(vals[21]);
      long hertz = sysconf(_SC_CLK_TCK);
      return UpTime() - (starttime / hertz);
    }
  }
  return 0;
}

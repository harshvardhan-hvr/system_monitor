// format.cpp
#include <string>
#include <sstream>
#include "format.h"
using std::string;
using std::ostringstream;

string Format::ElapsedTime(long seconds) {
  long h = seconds / 3600;
  long m = (seconds % 3600) / 60;
  long s = seconds % 60;
  ostringstream out;
  if (h < 10) out << '0';
  out << h << ":";
  if (m < 10) out << '0';
  out << m << ":";
  if (s < 10) out << '0';
  out << s;
  return out.str();
}

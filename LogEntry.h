#ifndef LOGENTRY_H
#define LOGENTRY_H

#include <string>

using namespace std;

struct LogEntry
{
    string date;
    string time;
    string level;
    string ip;
    string message;
};

#endif

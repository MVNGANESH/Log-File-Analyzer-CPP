
#ifndef LOGANALYZER_H
#define LOGANALYZER_H

#include <vector>
#include <map>
#include <unordered_map>
#include <string>

#include "LogEntry.h"

using namespace std;

class LogAnalyzer
{
private:

    vector<LogEntry> logs;

    map<string, int> levelFreq;

    unordered_map<string, int> ipCount;

    multimap<string, LogEntry> timestampLogs;

    int invalidRecords;

    // Validation functions
    bool isValidDate(string date);
    bool isValidTime(string time);
    bool isValidIP(string ip);
    bool isValidTimestamp(string timestamp);

public:

    LogAnalyzer();

    void readFile(string filename);

    void showTotal();

    void showLevelFrequency();

    void showTopIPs();

    void showAllIPCounts();

    void showErrorLogs();

    void searchKeyword(string keyword);

    void showRequestsInTimeWindow(
        string startTime, string endTime
    );
};

#endif

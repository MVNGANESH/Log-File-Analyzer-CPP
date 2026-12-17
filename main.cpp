
#include <iostream>
#include <string>
#include "LogAnalyzer.h"

using namespace std;

int main()
{
    LogAnalyzer analyzer;

    analyzer.readFile("logfile.txt");

    analyzer.showTotal();

    analyzer.showLevelFrequency();

    analyzer.showAllIPCounts();

    analyzer.showTopIPs();

    analyzer.showErrorLogs();

    string keyword;

    cout << "\nEnter keyword to search: ";
    getline(cin, keyword);

    analyzer.searchKeyword(keyword);

    string startTime, endTime;

    cout << "\nEnter start time (YYYY-MM-DD HH:MM:SS): ";
    getline(cin, startTime);

    cout << "Enter end time (YYYY-MM-DD HH:MM:SS): ";
    getline(cin, endTime);

    analyzer.showRequestsInTimeWindow(startTime, endTime);

    return 0;
}

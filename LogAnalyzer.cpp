
#include <iostream>
#include <fstream>
#include <sstream>
#include "LogAnalyzer.h"

using namespace std;

// Constructor
LogAnalyzer::LogAnalyzer()
{
    invalidRecords = 0;
}

// Validate date in YYYY-MM-DD format
bool LogAnalyzer::isValidDate(string date)
{
    if (date.length() != 10)
        return false;

    if (date[4] != '-' || date[7] != '-')
        return false;

    for (size_t i = 0; i < date.length(); i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (date[i] < '0' || date[i] > '9')
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (month < 1 || month > 12)
        return false;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
        daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1])
        return false;

    return true;
}

// Validate time in HH:MM:SS format
bool LogAnalyzer::isValidTime(string time)
{
    if (time.length() != 8)
        return false;

    if (time[2] != ':' || time[5] != ':')
        return false;

    for (size_t i = 0; i < time.length(); i++)
    {
        if (i == 2 || i == 5)
            continue;

        if (time[i] < '0' || time[i] > '9')
            return false;
    }

    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    int second = stoi(time.substr(6, 2));

    if (hour > 23 || minute > 59 || second > 59)
        return false;

    return true;
}

// Validate IPv4 address
bool LogAnalyzer::isValidIP(string ip)
{
    int parts = 0;
    string part = "";
    istringstream iss(ip);

    while (getline(iss, part, '.'))
    {
        if (part.empty() || part.length() > 3)
            return false;

        for (size_t i = 0; i < part.length(); i++)
        {
            if (part[i] < '0' || part[i] > '9')
                return false;
        }

        int value = stoi(part);

        if (value < 0 || value > 255)
            return false;

        parts++;
    }

    return parts == 4;
}

// Validate complete timestamp
bool LogAnalyzer::isValidTimestamp(string timestamp)
{
    if (timestamp.length() != 19)
        return false;

    if (timestamp[10] != ' ')
        return false;

    string date = timestamp.substr(0, 10);
    string time = timestamp.substr(11, 8);

    if (!isValidDate(date))
        return false;

    if (!isValidTime(time))
        return false;

    return true;
}

// Read log file and store valid records
void LogAnalyzer::readFile(string filename)
{
    ifstream fin(filename);

    if (!fin)
    {
        cout << "Failed to open the file" << endl;
        return;
    }

    string line;

    while (getline(fin, line))
    {
        if (line.empty())
            continue;

        LogEntry entry;
        istringstream iss(line);

        if (!(iss >> entry.date >> entry.time
                  >> entry.level >> entry.ip))
        {
            invalidRecords++;
            continue;
        }

        getline(iss, entry.message);

        size_t pos = entry.message.find_first_not_of(" \t");

        if (pos == string::npos)
        {
            invalidRecords++;
            continue;
        }

        entry.message = entry.message.substr(pos);

        if (entry.level != "INFO" &&
            entry.level != "WARN" &&
            entry.level != "ERROR")
        {
            invalidRecords++;
            continue;
        }

        if (!isValidDate(entry.date))
        {
            invalidRecords++;
            continue;
        }

        if (!isValidTime(entry.time))
        {
            invalidRecords++;
            continue;
        }

        if (!isValidIP(entry.ip))
        {
            invalidRecords++;
            continue;
        }

        logs.push_back(entry);

        levelFreq[entry.level]++;
        ipCount[entry.ip]++;

        string timestamp = entry.date + " " + entry.time;

        timestampLogs.insert(
            pair<string, LogEntry>(timestamp, entry)
        );
    }

    fin.close();

    cout << "\nLog file processing completed!" << endl;
    cout << "Valid records: " << logs.size() << endl;
    cout << "Invalid records: " << invalidRecords << endl;
}

// Display total entries
void LogAnalyzer::showTotal()
{
    cout << "\nTotal log entries: "
         << logs.size() << endl;
}

// Display log-level frequency
void LogAnalyzer::showLevelFrequency()
{
    cout << "\nLog Level Frequency:" << endl;

    map<string, int>::iterator it;

    for (it = levelFreq.begin();
         it != levelFreq.end(); it++)
    {
        cout << it->first << " : "
             << it->second << endl;
    }
}

// Display top 3 IP addresses
void LogAnalyzer::showTopIPs()
{
    vector<pair<string, int> > ipList;

    unordered_map<string, int>::iterator it;

    for (it = ipCount.begin(); it != ipCount.end(); it++)
    {
        ipList.push_back(
            pair<string, int>(it->first, it->second)
        );
    }

    for (size_t i = 0; i < ipList.size(); i++)
    {
        for (size_t j = i + 1; j < ipList.size(); j++)
        {
            if (ipList[j].second > ipList[i].second)
            {
                pair<string, int> temp = ipList[i];
                ipList[i] = ipList[j];
                ipList[j] = temp;
            }
        }
    }

    cout << "\nTop 3 IP Addresses:" << endl;

    size_t limit = 3;

    if (ipList.size() < 3)
        limit = ipList.size();

    for (size_t i = 0; i < limit; i++)
    {
        cout << ipList[i].first << " -> "
             << ipList[i].second << " requests" << endl;
    }
}

// Display all IP request counts
void LogAnalyzer::showAllIPCounts()
{
    cout << "\nRequests From All IP Addresses:" << endl;

    unordered_map<string, int>::iterator it;

    for (it = ipCount.begin(); it != ipCount.end(); it++)
    {
        cout << it->first << " -> "
             << it->second << " requests" << endl;
    }
}

// Display ERROR logs
void LogAnalyzer::showErrorLogs()
{
    cout << "\nError Logs:" << endl;

    bool found = false;

    for (size_t i = 0; i < logs.size(); i++)
    {
        if (logs[i].level == "ERROR")
        {
            cout << logs[i].date << " "
                 << logs[i].time << " "
                 << logs[i].level << " "
                 << logs[i].ip << " "
                 << logs[i].message << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No error logs found." << endl;
}

// Search logs using keyword
void LogAnalyzer::searchKeyword(string keyword)
{
    cout << "\nSearch results for: "
         << keyword << endl;

    bool found = false;

    for (size_t i = 0; i < logs.size(); i++)
    {
        if (logs[i].message.find(keyword) != string::npos)
        {
            cout << logs[i].date << " "
                 << logs[i].time << " "
                 << logs[i].level << " "
                 << logs[i].ip << " "
                 << logs[i].message << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No matching log entries found." << endl;
}

// Display logs within a specified time window
void LogAnalyzer::showRequestsInTimeWindow(
    string startTime, string endTime)
{
    cout << "\nChecking time window..." << endl;

    // Validate start timestamp
    if (!isValidTimestamp(startTime))
    {
        cout << "Invalid start timestamp!" << endl;
        return;
    }

    // Validate end timestamp
    if (!isValidTimestamp(endTime))
    {
        cout << "Invalid end timestamp!" << endl;
        return;
    }

    // Check chronological order
    if (startTime > endTime)
    {
        cout << "Error: Start timestamp cannot be later than end timestamp."
             << endl;
        return;
    }

    cout << "\nRequests between "
         << startTime << " and "
         << endTime << endl;

    int count = 0;

    multimap<string, LogEntry>::iterator it;

    for (it = timestampLogs.begin();
         it != timestampLogs.end(); it++)
    {
        if (it->first >= startTime &&
            it->first <= endTime)
        {
            cout << it->second.date << " "
                 << it->second.time << " "
                 << it->second.level << " "
                 << it->second.ip << " "
                 << it->second.message << endl;

            count++;
        }
    }

    cout << "Total requests in this time window: "
         << count << endl;
}

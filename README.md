

\# Log File Analyzer Using C++ STL Containers



\## Project Overview



The Log File Analyzer is a C++ application that reads and analyzes server log files using Standard Template Library (STL) containers.



It processes log records, identifies error messages, tracks IP address requests, searches keywords, and filters records within a specified timestamp range.



\## Technologies Used



\- C++

\- C++ Standard Template Library (STL)

\- File Handling

\- Object-Oriented Programming

\- GCC Compiler

\- Git and GitHub



\## STL Containers Used



| STL Container | Purpose |

|---|---|

| vector | Stores log records |

| map | Stores log-level frequency |

| unordered\_map | Counts requests per IP |

| multimap | Stores timestamp-based records |

| string | Handles log data |



\## Project Features



1\. Read records from logfile.txt.

2\. Validate dates, times and IPv4 addresses.

3\. Reject invalid log records.

4\. Calculate log-level frequency.

5\. Count requests from each IP address.

6\. Display the top three IP addresses.

7\. Display ERROR log records.

8\. Search logs using keywords.

9\. Filter records within a specified time window.

10\. Validate time-window inputs.



\## Log File Format



YYYY-MM-DD HH:MM:SS LOG\_LEVEL IP\_ADDRESS MESSAGE



Example:



2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed



Supported log levels:



\- INFO

\- WARN

\- ERROR



\## Project Structure



LogFileAnalyzer/

|

|-- main.cpp

|-- LogEntry.h

|-- LogAnalyzer.h

|-- LogAnalyzer.cpp

|-- logfile.txt

|-- README.md

|-- .gitignore



\## Compilation



Compile using GCC:



```bash

g++ -std=c++11 -Wall -Wextra -pedantic main.cpp LogAnalyzer.cpp -o loganalyzer.exe

```



\## Execution



On Windows PowerShell:



```powershell

.\\loganalyzer.exe

```



\## Sample Output



```text

Valid records: 10

Invalid records: 0



Log Level Frequency:

ERROR : 3

INFO : 5

WARN : 2



Top 3 IP Addresses:

192.168.0.1 -> 4 requests

192.168.0.2 -> 3 requests

192.168.0.3 -> 2 requests

```



\## Learning Outcomes



\- Practical usage of C++ STL containers.

\- File handling using ifstream.

\- Data validation.

\- Searching and sorting.

\- Object-oriented programming.

\- Modular C++ application development.



\## Author



MANNE VENKATANANDA GANESH






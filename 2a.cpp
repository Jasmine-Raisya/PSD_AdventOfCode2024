#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;
using vi = vector<int>;

//preprocessor macros
#define pb push_back //append vector end
#define INPUT_FILE "2.txt"

/**
 * @brief determine how many reports are "safe" based on the changes in their values.
 * Red Nosed Reports
 * *Input: multiple lines of numbers, each line representing a report.
 * * Expected Output: 421
 */

bool isSafe(const vi& report) { //(&)pass vector by reference, (const)function doesn't modify vector
    if (report.size() < 2) return true;
    bool increasing = report[1] > report[0];
    for (size_t i = 1; i < report.size(); ++i) {
        int diff = report[i] - report[i-1];
        // Rule 1 - Differences must be between 1 and 3
        if (abs(diff) < 1 || abs(diff) > 3) return false;
        // Rule 2 - All changes must be in the same direction
        if (increasing && diff <= 0) return false;
        if (!increasing && diff >= 0) return false;
    }
    return true;
}

int main()
{
    ios_base::sync_with_stdio(false); //sync off for faster I/O
    cin.tie(NULL); //untie cin from cout

    ifstream file(INPUT_FILE);
    if (!file) {
        cerr << "could not open " << INPUT_FILE << '\n';
        return 1;
    }

    string line;
    int safeCount = 0; //initialize running total
    while (getline(file, line)) {
        if (line.empty() || line[0] == '[') continue; //error handling
        stringstream ss(line); //tokenize line into numbers
        vi report; //report vector for current line
        int num;
        while (ss >> num) report.pb(num); //pb report vector with numbers from line
        if (!report.empty() && isSafe(report)) safeCount++;
    }
    std::cout << safeCount << std::endl;
    return 0;
}
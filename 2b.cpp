#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;
using vi = vector<int>;
#define pb push_back //append vector end
#define INPUT_FILE "2.txt"

/**
* @brief determine how many reports are "safe" based on the changes in their values, with a dampener.
 * Red Nosed Reports with Dampener
 * *Input: multiple lines of numbers, each line representing a report.
 * * Expected Output: 476
 */

bool isSafe(const vi& report) {
    if (report.size() < 2) return true;
    bool increasing = report[1] > report[0];
    for (size_t i = 1; i < report.size(); ++i) {
        int diff = report[i] - report[i-1];
        if (abs(diff) < 1 || abs(diff) > 3) return false;
        if (increasing && diff <= 0) return false;
        if (!increasing && diff >= 0) return false;
    }
    return true;
}

// Logic: Check if the report is already safe. If not, try removing each number one by one and check if the modified report is safe.
bool isSafeWithDampener(const vi& report) {
    if (isSafe(report)) return true;

    // try removing each element and check if the modified report is safe
    for (size_t i = 0; i < report.size(); ++i) {
        vi modifiedR;
        for (size_t j = 0; j < report.size(); ++j) {
            if (i == j) continue;
            modifiedR.push_back(report[j]);
        }
        if (isSafe(modifiedR)) return true;
    }
    return false;
}

// Count safe reports using dampener logic
int main()
{
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    ifstream file(INPUT_FILE);

    string line;
    int index = 1;
    int safeRepCount = 0;

    while (getline(file, line)) {
        if (line.empty() || line[0] == '[') continue;
        stringstream ss(line);
        vi report;
        int num;
        while (ss >> num) report.pb(num);
        if (!report.empty()) {
            // 1. Run the check once and store the result
            bool safe = isSafeWithDampener(report);

            // 2. Use that result to update the counter
            if (safe) safeRepCount++;

            // 3. Print the current index and increment it for the next line
            cout << "Report " << index << ": " << (safe ? "Safe" : "Unsafe") << endl;

            index++; // This MUST be inside the while loop to change every line
        }
    }
    index++;
    cout << safeRepCount << std::endl;
    return 0;
}
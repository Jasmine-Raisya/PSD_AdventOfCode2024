#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;
#define INPUT_FILE "5.txt"
/**
 * @brief Calculate total based on rules and updates from input file.
 * * Components: File reading, string parsing, unordered_map for rules, vector for updates, and sorting for median calculation.
 * * Expected Output: 5093
 */

int main() {
    ifstream file(INPUT_FILE);
    if (!file.is_open()) return 1;

    unordered_map<int, unordered_set<int>> rules;
    string line;

    while (getline(file, line) && !line.empty()) {
        if (line[0] == '[') continue;
        size_t sep = line.find('|');
        if (sep != string::npos) {
            rules[stoi(line.substr(0, sep))].insert(stoi(line.substr(sep + 1)));
        }
    }

    long long total = 0;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '[') continue;
        vector<int> update;
        stringstream ss(line);
        string val;
        while (getline(ss, val, ',')) update.push_back(stoi(val));

        bool was_invalid = false;
        for (size_t i = 0; i < update.size(); ++i) {
            for (size_t j = i + 1; j < update.size(); ++j) {
                if (rules[update[j]].count(update[i])) {
                    was_invalid = true; break;
                }
            }
        }

        if (was_invalid) {
            // Comparator
            sort(update.begin(), update.end(), [&](int a, int b) {
                if (rules[a].count(b)) return true;  // a must be before b
                return false;
            });
            total += update[update.size() / 2];
        }
    }

    cout << total << endl;
    return 0;
}
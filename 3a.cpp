#include <iostream>
#include <fstream>
#include <string>
#include <regex>

using namespace std;

#define INPUT_FILE "3.txt"
/**
 * @brief Sum Products of mul(X,Y) patterns in the input file
 * * Expected Output: 178538786
 */


int main() {
    ifstream file(INPUT_FILE);
    if (!file.is_open()) return 1;

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());

    // Regex for mul(X,Y), where X and Y are 1-3 digit numbers
    regex mul_regex(R"(mul\((\d{1,3}),(\d{1,3})\))");
    auto it = sregex_iterator(content.begin(), content.end(), mul_regex);
    auto end = sregex_iterator();

    long long total = 0;
    for (; it != end; ++it) {
        smatch match = *it;
        total += stoll(match[1]) * stoll(match[2]);
    }

    cout << total << endl;
    return 0;
}
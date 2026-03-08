#include <iostream>
#include <fstream>
#include <string>
#include <regex>

using namespace std;

#define INPUT_FILE "3.txt"
/**
 * * Components: File reading, regex matching, string manipulation, and arithmetic operations.
 * * Expected Output: 102467299.
 */

int main() {
    ifstream file(INPUT_FILE);
    if (!file.is_open()) return 1;

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());

    // Regex to find mul(X,Y), do(), or don't()
    regex pattern(R"(mul\((\d{1,3}),(\d{1,3})\)|do\(\)|don't\(\))");
    auto it = sregex_iterator(content.begin(), content.end(), pattern);
    auto end = sregex_iterator();

    long long total = 0;
    bool enabled = true;

    for (; it != end; ++it) {
        string instruction = it->str();
        if (instruction == "do()") {
            enabled = true;
        } else if (instruction == "don't()") {
            enabled = false;
        } else if (enabled) {
            total += stoll((*it)[1]) * stoll((*it)[2]);
        }
    }

    cout << total << endl;
    return 0;
}
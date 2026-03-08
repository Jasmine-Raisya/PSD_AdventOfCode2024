#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;
#define INPUT_FILE "4.txt"
/**
 * @brief Count "XMAS" within the grid in any of the 8 directions.
 * * Components: File reading, grid storage, directional checking, and counting matches.
 * * Expected Output: 1972
 */

int main() {
    ifstream file(INPUT_FILE);
    if (!file.is_open()) return 1;

    vector<string> grid;
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line[0] != '[') grid.push_back(line);
    }

    int rows = grid.size(), cols = grid[0].size();
    int count = 0;

    auto check = [&](int r, int c, char m1, char s1, char m2, char s2) {
        return grid[r-1][c-1] == m1 && grid[r+1][c+1] == s1 &&
               grid[r-1][c+1] == m2 && grid[r+1][c-1] == s2;
    };

    for (int r = 1; r < rows - 1; ++r) {
        for (int c = 1; c < cols - 1; ++c) {
            if (grid[r][c] == 'A') {
                if ((check(r, c, 'M', 'S', 'M', 'S')) ||
                    (check(r, c, 'S', 'M', 'S', 'M')) ||
                    (check(r, c, 'M', 'S', 'S', 'M')) ||
                    (check(r, c, 'S', 'M', 'M', 'S'))) {
                    count++;
                }
            }
        }
    }
    cout << count << endl;
    return 0;
}
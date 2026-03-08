#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;
#define INPUT_FILE "4.txt"
/**
 * @brief Count occurrences of "XMAS" in the grid in any of the 8 directions.
 * * Components: File reading, grid storage, directional checking, and counting matches.
 * * Expected Output: 2578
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
    int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    string target = "XMAS";
    int count = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            for (int d = 0; d < 8; ++d) {
                bool match = true;
                for (int i = 0; i < 4; ++i) {
                    int nr = r + dr[d] * i, nc = c + dc[d] * i;
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] != target[i]) {
                        match = false; break;
                    }
                }
                if (match) count++;
            }
        }
    }
    cout << count << endl;
    return 0;
}
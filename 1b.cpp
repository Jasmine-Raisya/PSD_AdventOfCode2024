#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

/**
 * @brief Calculate similarity score between two lists.
 * * Components: Hash table to count occurrences in right list, vector for left list, and loop to calculate score.
 * * * Expected Output: 24349736.
 */

using namespace std;

/* TYPES */
#define ll long long
#define vi vector<int>
#define mii unordered_map<int, int>

/* FUNCTIONS */
#define f(i,s,e) for(int i=s;i<e;i++)
#define pb push_back

/* FILES */
#define INPUT_FILE "1.txt"

/* UTILITY: Print vector */
template <class T>
void print_v(vector<T> &v) { 
    cout << "{ ";
    for (auto x : v) cout << x << " ";
    cout << "}\n";
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream file(INPUT_FILE);
    if (!file.is_open()) {
        cerr << "Error: " << INPUT_FILE << " not found." << endl;
        return 1;
    }

    vi left;
    mii right_counts;  // hash table: count occurrences in right list
    string token;
    bool is_left = true;

    // Parse input: alternate tokens between left and right
    while (file >> token) {
        if (token.empty() || token[0] == '[')
            continue;
        try {
            int val = stoi(token); //parse str to int
            if (is_left)
                left.pb(val); //add to vector left
            else
                right_counts[val]++; //increment count in hash table for right
            is_left = !is_left; //flip on loop iteration to alternate between left and right lists
        } catch (...) {
            continue;
        }
    }

    // Calculate similarity score: sum of (num_left * freq_in_right)
    ll similarity_score = 0; //init running total for similarity score
    for (int num : left) { //for each element in vector left
        similarity_score += ll(num) * right_counts[num];
    }

    cout << "Similarity score: " << similarity_score << endl;
    return 0;
}
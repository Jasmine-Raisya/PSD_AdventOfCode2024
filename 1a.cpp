#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

using vi = vector<int>;
using ll = long long;

#define pb push_back 
#define INPUT_FILE "1.txt"

/**
 * @brief calculate total distance between two lists of numbers.
 * * Input: two lists of numbers, separated by brackets and commas.
 * * Expected Output: 1189304.
 */

int main()
{
    ios_base::sync_with_stdio(false); 
    cin.tie(NULL); 

    ifstream file(INPUT_FILE);
    if (!file) {
        cerr << "could not open " << INPUT_FILE << '\n';
        return 1;
    }

    // token-by-token >> the input become '[x,y]' per line;

    vi l_list, r_list; // vectors holding the left and right numbers(list) from the input
    string tok;

    while (file >> tok) { //read next token from input
        if (tok.empty() || tok[0] == '[') //on empty token or token starting with '[', skip to next
            continue;
        try {
            int v = stoi(tok); //parse str to int v --> immediately pushed to one of the vectors
            if (l_list.size() == r_list.size()) //same size, add to left
                l_list.pb(v);
            else //if not add to right
                r_list.pb(v);
        } catch (...) {
            // on failure, ignore token(n), skip to token(n-1)
        }
    }

    //LOGIC STARTS HERE
    sort(l_list.begin(), l_list.end());
    sort(r_list.begin(), r_list.end());

    ll total_distance = 0; //init total distance
    for (int i = 0; i < (int)l_list.size(); ++i) //loop from i = 0 to i = size of list - 1, increment loop counter by one in each iteration wince loop dont have return value
        total_distance += ll(abs(l_list[i] - r_list[i])); //cast to ll, running total

    cout << "Total distance between the lists: " << total_distance << '\n';
    return 0;
}
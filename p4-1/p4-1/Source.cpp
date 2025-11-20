#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    
    int n = 7, m = 8;
    cout << n << " " << m << endl;

    
    vector<pair<int, int>> edges = {
        {1, 2},
        {2, 3},
        {3, 4},
        {4, 5},  
        {5, 6},
        {6, 1},
        {5, 7},
        {7, 1},
    };

    
    for (auto& edge : edges) {
        cout << edge.first << " " << edge.second << endl;
    }

    return 0;
}

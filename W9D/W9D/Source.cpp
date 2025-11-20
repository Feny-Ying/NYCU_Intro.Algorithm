#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

void printmatrix(const vector<vector<int>>& split, int i, int j) {
    if (i == j) {
        cout << "(A" << (i + 1)<<")";  
    }
    else {
        cout << "(";
        printmatrix(split, i, split[i][j]);
        printmatrix(split, split[i][j] + 1, j);
        cout << ")";
    }
}

int main() {
    int n;
    cin >> n; 
    vector<int> dimensions(n + 1);

    for (int i = 0; i <= n; ++i) {
        cin >> dimensions[i];
    }


    vector<vector<int>> dp(n, vector<int>(n, 0));
    vector<vector<int>> split(n, vector<int>(n, 0));
 
    for (int L = 2; L <= n; ++L) {
        for (int i = 0; i <= n - L; ++i) {
            int j = i + L - 1;
            dp[i][j] = INT_MAX;

            for (int k = i; k < j; ++k) {
                int cost = dp[i][k] + dp[k + 1][j] + dimensions[i] * dimensions[k + 1] * dimensions[j + 1];
                if (cost < dp[i][j]) 
                {
                    dp[i][j] = cost;
                    split[i][j] = k; 
                }
            }
        }
    }

  
    cout << dp[0][n - 1] << endl;
    printmatrix(split, 0, n - 1);
    cout << endl;

    return 0;
}

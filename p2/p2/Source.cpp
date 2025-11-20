#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    // DP table to store the length of the LCP between substring starting at i and j
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    long long result = 0;

    // Fill the DP table by calculating LCP lengths for all pairs (i, j)
    for (int i = n - 1; i >= 0; --i) {
        for (int j = n - 1; j >= 0; --j) {
            if (s[i] == s[j]) {
                dp[i][j] = dp[i + 1][j + 1] + 1;
            }
            result += dp[i][j];
        }
    }

    cout << result << endl;
    return 0;
}

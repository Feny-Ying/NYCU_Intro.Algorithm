#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Item {
    long long length;
    long long cost;
};

int main() {
    int n;
    long long x;
    cin >> n >> x;

    vector<Item> items(n);
    long long maxCost = 0;

    for (int i = 0; i < n; ++i) {
        cin >> items[i].length;
    }
    for (int i = 0; i < n; ++i) {
        cin >> items[i].cost;
        maxCost += items[i].cost;
    }

    vector<long long> dp(maxCost + 1, -1);
    dp[0] = 0;

    for (const auto& item : items) {
        for (long long j = maxCost; j >= 0; --j) {
            if (dp[j] != -1 && j + item.cost <= maxCost) {
                dp[j + item.cost] = max(dp[j + item.cost], dp[j] + item.length);
            }
        }
    }

    long long minCost = LLONG_MAX;
    for (long long cost = 0; cost <= maxCost; ++cost) {
        if (dp[cost] >= x) {
            minCost = min(minCost, cost);
        }
    }

    if (minCost == LLONG_MAX) {
        cout << -1 << endl;
    }
    else {
        cout << minCost << endl;
    }
    return 0;
}
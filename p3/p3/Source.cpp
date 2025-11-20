#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int L, n;
    cin >> L >> n;

    vector<int> sticks(n);
    for (int i = 0; i < n; i++) {
        cin >> sticks[i];
    }

    // Use a min-heap (priority queue) to manage the lengths
    priority_queue<int, vector<int>, greater<int>> pq;

    // Add all stick lengths to the heap
    for (int i = 0; i < n; i++) {
        pq.push(sticks[i]);
    }

    long long total_cost = 0;

    // Keep combining the two smallest pieces until only one remains
    while (pq.size() > 1) {
        // Extract the two smallest elements
        int first = pq.top(); pq.pop();
        int second = pq.top(); pq.pop();

        // The cost of this operation is the sum of the two smallest pieces
        int cost = first + second;
        total_cost += cost;

        // Add the combined piece back to the heap
        pq.push(cost);
    }

    // The total cost accumulated is the minimum cost required
    cout << total_cost << endl;

    return 0;
}

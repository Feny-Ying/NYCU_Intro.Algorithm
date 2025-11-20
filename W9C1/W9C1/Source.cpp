#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Event {
public:
    long long start, end, val;

 
    Event(long long start, long long end, long long val) : start(start), end(end), val(val) {}
};


int findLastEvent(const vector<Event>& events, int key) {
    int left = 0, right = key - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (events[mid].end < events[key].start) {
            if (mid == key - 1 || events[mid + 1].end >= events[key].start) {
                return mid;
            }
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    int n;
    cin >> n;
    vector<Event> events;
    vector<long long> dp(n, 0);

    for (int i = 0; i < n; i++) {
        long long start, end, val;
        cin >> start >> end >> val;
        events.emplace_back(start, end, val); 
    }

    
    sort(events.begin(), events.end(), [](const Event& e1, const Event& e2) {
        return e1.end < e2.end;
        });

    
    dp[0] = events[0].val;
    for (int i = 1; i < events.size(); i++) {
        int j = findLastEvent(events, i);
        
        if (j != -1)
            dp[i] = max(dp[i - 1], dp[j] + events[i].val);
        else
            dp[i] = max(dp[i - 1], events[i].val);
    }

    
    cout << dp[n - 1] << endl;
    return 0;
}

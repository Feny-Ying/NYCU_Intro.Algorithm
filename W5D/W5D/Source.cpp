#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include<iostream>

using namespace std;


class Node {
public:
    int left, right, count, length;
};


class SegmentTree {
private:
    vector<Node*> treeNodes;
    vector<int> ysort;


    void pushUp(int index) {
        if (treeNodes[index]->count)
            treeNodes[index]->length = ysort[treeNodes[index]->right + 1] - ysort[treeNodes[index]->left];
        else if (treeNodes[index]->left == treeNodes[index]->right)
            treeNodes[index]->length = 0;
        else
            treeNodes[index]->length = treeNodes[index << 1]->length + treeNodes[index << 1 | 1]->length;
    }


    void build(int index, int left, int right) {
        treeNodes[index]->left = left;
        treeNodes[index]->right = right;
        if (left != right) {
            int mid = (left + right) >> 1;
            build(index << 1, left, mid);
            build(index << 1 | 1, mid + 1, right);
        }
    }

public:

    SegmentTree(vector<int>& nums) {
        ysort = nums;
        int n = nums.size() - 1;
        treeNodes.resize(n << 2);
        for (int i = 0; i < treeNodes.size(); ++i) treeNodes[i] = new Node();
        build(1, 0, n - 1);
    }


    void modify(int index, int left, int right, int k) {
        if (treeNodes[index]->left >= left && treeNodes[index]->right <= right)
            treeNodes[index]->count += k;
        else {
            int mid = (treeNodes[index]->left + treeNodes[index]->right) >> 1;
            if (left <= mid) modify(index << 1, left, right, k);
            if (right > mid) modify(index << 1 | 1, left, right, k);
        }
        pushUp(index);
    }


    int query() {
        return treeNodes[1]->length;
    }
};

class Solution {
public:



    long long rectangleArea(vector<vector<int>>& rectangles) {
        int n = rectangles.size();
        vector<vector<int>> segments(n << 1);
        set<int> yAxisValues;
        int index = 0;


        for (auto& rectangle : rectangles) {
            int x1 = rectangle[0], y1 = rectangle[1], x2 = rectangle[2], y2 = rectangle[3];
            segments[index++] = { x1, y1, y2, 1 };
            segments[index++] = { x2, y1, y2, -1 };
            yAxisValues.insert(y1);
            yAxisValues.insert(y2);
        }


        sort(segments.begin(), segments.end());


        unordered_map<int, int> y_to_index;
        index = 0;
        for (int yValue : yAxisValues) y_to_index[yValue] = index++;


        vector<int> sortedYCoords(yAxisValues.begin(), yAxisValues.end());


        SegmentTree* tree = new SegmentTree(sortedYCoords);

        long long answer = 0;

        for (int i = 0; i < segments.size(); ++i) {
            auto& segment = segments[i];
            int x = segment[0], y1 = segment[1], y2 = segment[2], k = segment[3];
            if (i > 0) answer += (long long)tree->query() * (x - segments[i - 1][0]);
            tree->modify(1, y_to_index[y1], y_to_index[y2] - 1, k);
        }


        return answer;
    }
};

int main()
{
    long long  area = 0;
    int n, x1, x2, y1, y2;
    cin >> n;
    Solution sl;
    vector<vector<int>> rectangles(n);

    for (int i = 0; i < n; i++)
    {
        cin >> x1 >> y1 >> x2 >> y2;
        rectangles[i].push_back(x1);
        rectangles[i].push_back(y1);
        rectangles[i].push_back(x2);
        rectangles[i].push_back(y2);
    }
    area = sl.rectangleArea(rectangles);
    cout << area;
    return 0;
}
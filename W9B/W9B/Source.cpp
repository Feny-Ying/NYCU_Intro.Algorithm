#include<iostream>
#include<vector>
#include <set>
#include <unordered_map>
#include<string>
using namespace std;



class Node
{
public:
	int left, right, length, count;
};

class SegTree
{
private:
	vector<Node*> treeNodes;
	vector<int> linesort;

	void build(int index, int left, int right)
	{
		treeNodes[index]->left = left;
		treeNodes[index]->right = right;
		if (left != right)
		{
			int m = (left + right) >> 1;
			build(index << 1, left, m);
			build(index << 1 | 1, m + 1, right);
		}

	}

	void pushUp(int index)
	{
		if (treeNodes[index]->count)
		{
			treeNodes[index]->length = linesort[treeNodes[index]->right + 1] - linesort[treeNodes[index]->left];
		}
		else if (treeNodes[index]->left == treeNodes[index]->right)
		{

			treeNodes[index]->length = 0;
		}
		else
		{
			treeNodes[index]->length = treeNodes[index << 1]->length + treeNodes[index << 1 | 1]->length;
		}
	}

public:
	SegTree(vector<int> line)
	{
		int num = line.size() - 1;
		linesort = line;
		treeNodes.resize(num << 2);
		for (int i = 0; i < treeNodes.size(); ++i) treeNodes[i] = new Node();
		build(1, 0, num - 1);
	}

	void modify(int index, int left, int right, int k)
	{
		if (treeNodes[index]->left >= left && treeNodes[index]->right <= right)
		{
			treeNodes[index]->count += k;

		}
		else
		{
			int m = (treeNodes[index]->left + treeNodes[index]->right) >> 1;
			if (left <= m) modify(index << 1, left, right, k);
			if (m < right) modify(index << 1 | 1, left, right, k);

		}
		pushUp(index);
	}

	long long query()
	{
		return treeNodes[1]->length;
	}
};


int main()
{
	int n;
	cin >> n;
	set<int> yAxisValues;
	int index = 0;
	int val;
	vector<int> line;
	while (n--)
	{
		cin >> val;
		line.push_back(val);
	}

	SegTree* tree = new SegTree(line);
	int q;
	cin >> q;
	string command;
	while (q--)
	{
		cin >> command;
		if (command == "insert")
		{
			int left, right;
			cin >> left >> right;
			tree->modify(1, left - 1, right - 2, 1);
		}
		else if (command == "report")
		{
			cout << tree->query() << endl;
		}
		else if (command == "delete")
		{
			int left, right;
			cin >> left >> right;
			tree->modify(1, left - 1, right - 2, -1);
		}

	}

	return 0;
}
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;


int special_segment(vector<vector<int>> arr, vector<int> indexarr, int left, int right)
{
		if ((left >= right)||((right-left)==1))
		{
			return 0;
		}
		int count=0;
		vector<int> temp = *max_element(arr.begin() + left, arr.begin() + right, [](vector<int> p, vector<int> q) {return p[0] < q[0]; });
		int maxindex = temp[1];
		int leftlen = (arr[maxindex][1] - 1) - left;
		int rightlen = right - arr[maxindex][1] + 1;
		if (leftlen < rightlen)
		for (int i = left; i < (arr[maxindex][1]-1); i++)
		{
			int o = arr[maxindex][0] - arr[i][0];
			if (o >= 1 && o <= arr.size() && arr[maxindex][1] < indexarr[o] && indexarr[o] <= arr[maxindex][1]+ rightlen)
				count++;
		}
		else for (int i = arr[maxindex][1]; i <= right; i++)
		{
			int o = arr[maxindex][0] - arr[i][0];
			if (o >= 1 && o <= arr.size() && left+1 <= indexarr[o] && indexarr[o] <= left+ leftlen)
				count++;
		}

	count += special_segment(arr, indexarr, arr[maxindex][1], right);
	count += special_segment(arr, indexarr, left, arr[maxindex][1] - 2);
	return count;
}




int main()
{
	int n, index=1;
	cin >> n;
	vector<vector<int>> arr(n);
	vector<int>	indexarr(n+1);
	while (n--)
	{
		int val;
		cin >> val;
		arr[index - 1].push_back(val);
		arr[index - 1].push_back(index);
		indexarr[val] = index;
		index++;
	}

	cout << special_segment(arr, indexarr, 0, arr.size() - 1);

	return 0;
}
#include<iostream>
#include<vector>
using namespace std;


class Solution
{
	private:
		vector<int> arr;
		long long count;
	public:
		Solution(vector<int> arr)
		{
			this->arr = arr;
			count = 0;
		}
	
		long long findcount()
		{
			return count;
		}

		void Merge(int l, int m, int r)
		{
			vector<int> help(r+1);
			if (l == r) return;
			int a = l;
			int i = l, j = m + 1;
			for (; i <= m && j <= r;)
			{
				if (arr[i] > arr[j])
				{
					count+=(m-i+1);
				}
				help[a++] = arr[i] < arr[j] ? arr[i++] : arr[j++];
			}
			while (i <= m)
			{
				help[a++] = arr[i++];
			}
			while (j <= r)
			{
				help[a++] = arr[j++];
			}
	
			for (int k = l; k <= r; k++)
			{
				arr[k] = help[k];
			}
		}
	
		void Mergesort(int l, int r)
		{
			if (l >= r) return;
			int m = (l + r) / 2;
			Mergesort(l, m);
			Mergesort(m + 1, r);
			Merge(l, m, r);
		}
};



int main()
{
	vector<int> arr;
	int n;
	cin >> n;
	while (n--)
	{
		int val;
		cin >> val;
		arr.push_back(val);
	}

	Solution answer(arr);
	answer.Mergesort(0, arr.size() - 1);

	cout << answer.findcount();
	
	return 0;
}


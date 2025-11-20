#include <iostream>
using namespace std;


long long int fuck(long long int n)
{
	long long low = 1, high = n * n, mid, ct;


	while (low < high)
	{
		mid = (low + high) / 2;
		ct = 0;

		for (int i = 1; i <= n; i++)
		{
			ct += min(n, mid / i);
		}


		if (ct < (n * n + 1) / 2)
		{
			low = mid + 1;
		}
		else
		{
			high = mid;
		}
	}

	return low;
}


int main() {
	long long n;
	cin >> n;
	cout << fuck(n) << endl;
	return 0;
}

/*
long long median_matrix(int n)
{
	long long low=1;high=n*n,cnt=0;
	long long mid=(low+high)/2;

	while(low<high)
	{
		for(int i=1;i<=n;i++)
		{
			cnt+=min(n,mid/i);
		}

		if(cnt<(n*n+1)/2)
		{
			low=mid+1;
		}else
		{
			hugh =mid;
		}
	}

	return low;
}
*/
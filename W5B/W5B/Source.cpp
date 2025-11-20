#include<iostream>
using namespace std;
#define mod 1000000007

/*
long long fast_exponentiation(int a, int b) {
	if (b == 0)	return 1;
	long long half = fast_exponentiation(a, b / 2);
	half = (half * half) % mod;

	if (b % 2 == 1)		return (half * a) % mod;
	else	return half;
}*/

long long fast_exponentiation(long long a, long long b) {
	if (b == 0) return 1;
	long long half = fast_exponentiation(a, b / 2);
	half = (half * half) % mod;

	if (b % 2) return (half * a) % mod;
	else return half;

}

int main()
{
	int n;
	cin>>n;

	while (n--)
	{
		int a, b;
		cin >> a >> b;
		cout << fast_exponentiation(a, b) % mod <<endl;
	}


	return 0;
}




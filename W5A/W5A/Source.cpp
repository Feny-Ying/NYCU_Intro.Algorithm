/* probID: W5-A-Quick-Select */
#include<iostream>
#include <time.h>
#include <stdio.h>
using namespace std;

void swap(int* p, int* q)
{
	int temp = *p;
	*p = *q;
	*q = temp;
}

int In_Place_Partition(int A[], int left, int right, int key)
{
	swap(&A[key], &A[left]);
	int i, j;
	i = left + 1;
	j = right;
	while (i <= j)
	{
		while (i <= j && A[i] <= A[left])
		{
			i++;
		}

		while (i <= j && A[j] > A[left])
		{
			j--;
		}
		if (i < j)
		{
			swap(&A[i], &A[j]);
			i++;
			j--;
		}

	}
	swap(&A[left], &A[j]);

	return j;
}

int quick_select(int A[], int left, int right, int k)
{
	srand(time(NULL));
	if (left == right) return A[left];

	int i = left + rand() % (right - left);

	int pivot = In_Place_Partition(A, left, right, i);
	int key = pivot +1;
	if (k == key) return A[pivot];
	else if (k < key) return quick_select(A, left, pivot-1, k);
	else if (k > key)	return quick_select(A, pivot+1, right, k);
}


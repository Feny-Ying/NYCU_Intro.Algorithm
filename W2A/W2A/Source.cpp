/* probID: W3-A-QuickSort */
#include <stdio.h>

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

void recursive_quick_sort(int A[], int left, int right)
{
	if (right - left < 1)  return;

	int key =In_Place_Partition(A, left, right, (left + right) / 2);

	recursive_quick_sort(A, left, key - 1);
	recursive_quick_sort(A, key + 1, right);
}

void quick_sort(int A[], int n)
{
	// Start the recursive sorting
	recursive_quick_sort(A, 0, n - 1);
}



#include "trap.h"

#define N 8

int a[N] = {5,1,3,6,2,7,0,4};

int partition(int *a, int p, int q)
{
	int pivot = a[p];
	int i = p, j = q;
	while (i < j)
	{
		while (i < j && a[j] > pivot)
			j--;
		a[i] = a[j];

		while (i < j && a[i] <= pivot)
			i++;
		a[j] = a[i];
	}

	a[i] = pivot;
	return i;
}

void quick_sort(int *a, int p, int q)
{
	if (p >= q)
		return;

	int m = partition(a, p, q);
	quick_sort(a, p, m - 1);
	quick_sort(a, m + 1, q);
}

int main()
{
	quick_sort(a, 0, N - 1);

	int i;
	for (i = 0; i < N; i++)
	{
		nemu_assert(a[i] == i);
	}

	quick_sort(a, 0, N - 1);

	for (i = 0; i < N; i++)
	{
		nemu_assert(a[i] == i);
	}

	HIT_GOOD_TRAP;

	return 0;
}

#include "trap.h"

int test_data[] = {0, 1};
int ans[] = {0, 0x1,1,2};
#define NR_DATA (sizeof(test_data) / sizeof(test_data[0]))

int main()
{
	int i, j, ans_idx = 0;
	for (i = 0; i < NR_DATA; i++)
	{
		for (j = 0; j < NR_DATA; j++)
		{
			// BREAK_POINT;
            
			nemu_assert((test_data[i] + test_data[j]) == ans[ans_idx++]);
			if(i==1 && j==1)			
                HIT_GOOD_TRAP;
		}
	}

	nemu_assert(i == NR_DATA);
	nemu_assert(j == NR_DATA);

	HIT_GOOD_TRAP;

	return 0;
}

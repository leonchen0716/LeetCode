#include <stdio.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** fourSum(int* nums, int numsSize, int target, int* returnSize, int** returnColumnSizes){

  int  BaseSize;
  int  **ReturnArray;
  int  Index;
  int  Index2;
  int  Sum;
  int  Left;
  int  Right;
  int  TwoSum;
  int  TempResult[4];
  int  IndexFound;

  *returnSize = 0;
  *returnColumnSizes = NULL;
  if (numsSize < 4 || nums == NULL) {
    return NULL;
  }
  BaseSize = 0x10;
  ReturnArray = (int **) malloc (BaseSize * sizeof (int *));
  *returnColumnSizes = (int *) malloc (BaseSize * sizeof (int));

  qsort(nums, numsSize, sizeof(int), cmp);

  for (Index = 0; Index < numsSize - 3; Index++) {
    if(Index > 0 && nums[Index] == nums[Index - 1]) {
      continue;
    }
    for (Index2 = Index + 1; Index2 < numsSize - 2; Index2++) {
      if(Index2 > Index + 1 && nums[Index2] == nums[Index2 - 1]) {
        continue;
      }
      TwoSum = nums[Index] + nums[Index2];
      //
      // To prevent from [1000000000, 1000000000, 1000000000, 1000000000] test case
      // causes int overflow so check the TwoSum value here. Also this check also
      // can reduce unnecessary check.
      //
      if (TwoSum > target && TwoSum > 0) {
        continue;
      }
      Left = Index2 + 1;
      Right = numsSize - 1;
	    while (Left < Right) {
	    	Sum = TwoSum + nums[Left] + nums[Right];
	    	if (Sum > target) {
	    		Right--;
	    	} else if (Sum < target) {
	    		Left++;
	    	} else {
	    		ReturnArray[*returnSize] = (int*)calloc(4, sizeof(int));
	    	  ReturnArray[*returnSize][0] = nums[Index];
	    	  ReturnArray[*returnSize][1] = nums[Index2];
	    		ReturnArray[*returnSize][2] = nums[Left];
	    		ReturnArray[*returnSize][3] = nums[Right];
	    		(*returnColumnSizes)[*returnSize] = 4;
	    		(*returnSize)++;
	    		while (Left < Right && nums[Left] == nums[Left + 1]) {
	    			Left++;
	    		}
	    		while (Left < Right && nums[Right] == nums[Right - 1]) {
	    			Right--;
	    		}
	    		Left++;
	    		Right--;
	    	}
	    	if (*returnSize == BaseSize) {
	    		BaseSize *= 2;
	    		ReturnArray = (int**)realloc(ReturnArray, BaseSize * sizeof(int*));
	    		(*returnColumnSizes) = (int*)realloc((*returnColumnSizes), BaseSize * sizeof(int));
	    	}
	    }
    }
  }
  return ReturnArray;
}

int
main (
  void
  )
{
	int num[] = {1,0,-1,0,-2,2};

	int* nums = (int*)num;
	int numsSize = sizeof(num) / sizeof(int);
  int returnSize;
  int *returnColumnSizes;
	int **res;
  int nums2[] = {2,2,2,2,2};
  int numsSize2 = sizeof(nums2) / sizeof(int);

	res = fourSum(nums, numsSize, 0, &returnSize, &returnColumnSizes);
	for (int i = 0; i < returnSize; i++) {
		for (int j = 0; j < 4; j++) {
			printf("%d ", res[i][j]);
		}
		printf("\n");
	}
	res = fourSum(nums2, numsSize2, 8, &returnSize, &returnColumnSizes);
	for (int i = 0; i < returnSize; i++) {
		for (int j = 0; j < 4; j++) {
			printf("%d ", res[i][j]);
		}
		printf("\n");
	}

  return 0;
}
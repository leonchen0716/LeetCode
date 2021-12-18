#include <stdio.h>

#define MAX 10
#define SWAP(x,y) {int t; t = x; x = y; y = t;}

int
Partition2 (
  int     *Number,
  int     Left,
  int     Right
  )
{
  int LeftIndex;
  int RightIndex;
  int Pivot;

  Pivot = Number[Left];
  LeftIndex = Left + 1;
  RightIndex = Right;

  while (1) {
    while (LeftIndex <= Right) {
      if (Number[LeftIndex] > Pivot) {
        break;
      }
      LeftIndex++;
    }
    while (RightIndex > Left) {
      if (Number[RightIndex] < Pivot) {
        break;
      }
      RightIndex--;
    }
    if (RightIndex < LeftIndex) {
      break;
    }
    SWAP (Number[LeftIndex], Number[RightIndex]);
  }
  SWAP (Number[Left], Number[RightIndex]);
  return RightIndex;
}

void
QuickSort2(
  int     *Number,
  int     Left,
  int     Right
  )
{
  int Pivot;
  if(Left >= Right) {
    return;
  }
  Pivot = Partition2 (Number, Left, Right);
  QuickSort2 (Number, Left, Pivot - 1);
  QuickSort2 (Number, Pivot + 1, Right);
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

  int  BaseSize;
  int  **ReturnArray;
  int  Index;
  int  Sum;
  int  Left;
  int  Right;

  *returnSize = 0;
  *returnColumnSizes = NULL;
  if (numsSize < 3 || nums == NULL) {
    return NULL;
  }
  BaseSize = 0x10;
  ReturnArray = (int **) malloc (BaseSize * sizeof (int *));
  *returnColumnSizes = (int *) malloc (BaseSize * sizeof (int));
  printf ("Start quick sort\n");
  QuickSort2 (nums, 0, numsSize - 1);
  printf ("End quick sort\n");

  for (Index = 0; Index < numsSize - 2; Index++) {
    if (nums[Index] > 0) {
      break;
    }
    Left = Index + 1;
    if (nums[Index] + nums[Left] > 0) {
      break;
    }
		if (Index > 0 && nums[Index] == nums[Index - 1]) {
			continue;
		}
    Right = numsSize - 1;
		while (Left < Right) {
			Sum = nums[Index] + nums[Left] + nums[Right];
			if (Sum > 0) {
				Right--;
			} else if (Sum < 0) {
				Left++;
			} else {
				ReturnArray[*returnSize] = (int*)calloc(3, sizeof(int));
				ReturnArray[*returnSize][0] = nums[Index];
				ReturnArray[*returnSize][1] = nums[Left];
				ReturnArray[*returnSize][2] = nums[Right];

				(*returnColumnSizes)[*returnSize] = 3;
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
  return ReturnArray;

}

int
main (
  void
  )
{
	int num[] = { -1, 0, 1, 2, -1, -4 };
	int* nums = (int*)num;
	int numsSize = sizeof(num) / sizeof(int);
	int* returnSize = (int*)calloc(1, sizeof(int));
	int** returnColumnSizes = (int**)malloc(sizeof(int*) * (numsSize * (numsSize - 1) * (numsSize - 2)) / 6);
	int** res = threeSum(nums, numsSize, returnSize, returnColumnSizes);

	for (int i = 0; i < *returnSize; i++) {
		for (int j = 0; j < 3; j++) {
			printf("%d ", res[i][j]);
		}
		printf("\n");
	}
	return 0;

  return 0;
}
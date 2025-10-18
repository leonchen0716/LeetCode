#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}


#if 0
typedef struct {
  int            Id;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;


HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}

HASH_DATA * AddValue (int Value) {

  if(FindValue(Value) != NULL){
    return NULL;
  }
  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(t, Id, Data);
  return Data;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// You are given an integer array nums and an integer k.
//
// You are allowed to perform the following operation on each element of the array at most once:
//
// Add an integer in the range [-k, k] to the element.
// Return the maximum possible number of distinct elements in nums after performing the operations.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// 0 <= k <= 10^9
//
// Runtime  389    ms  Beats  14.29%
// Memory   111.85 MB  Beats  0.00%
//
int maxDistinctElements(int* nums, int numsSize, int k) {
  int         Res;
  HASH_DATA   *Data;
  int         NextStart;
  bool        Found;

  qsort(nums, numsSize, sizeof(int), cmp);
  t = NULL;
  Res   = 0;

  NextStart = nums[0] - k;
  for (int i = 0; i < numsSize; i++) {
    Found = false;
    NextStart = MAX (NextStart, nums[i] - k);
    for (int j = NextStart; j <= nums[i] + k; j++) {
      if (AddValue (j) != NULL) {
        Res++;
        NextStart = j + 1;
        Found = true;
        break;
      }
    }
    if (!Found) {
      NextStart = nums[i] + k + 1;
    }
  }
  FreeHash ();
  return Res;
}
#endif

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// You are given an integer array nums and an integer k.
//
// You are allowed to perform the following operation on each element of the array at most once:
//
// Add an integer in the range [-k, k] to the element.
// Return the maximum possible number of distinct elements in nums after performing the operations.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// 0 <= k <= 10^9
//
// Runtime  138    ms  Beats  42.86%
// Memory   18.26  MB  Beats  42.86%
//
int maxDistinctElements(int* nums, int numsSize, int k) {
  int         Res;
  int         NextStart;

  //
  // Check other solution and rethink again.
  // Needn't using hash table here, using greedy is enough.
  //
  qsort(nums, numsSize, sizeof(int), cmp);
  Res   = 0;
  NextStart = nums[0] - k;
  for (int i = 0; i < numsSize; i++) {
    NextStart = MAX (NextStart, nums[i] - k);
    if (NextStart <= nums[i] + k) {
      Res++;
      NextStart++;
    }
  }
  return Res;
}

int
main (
  void
  )
{
  int   nums1[] = {1,2,2,3,3,4};
  int   nums2[] = {4,4,4,4};
  int   Res;
  //
  // Example 1:
  //
  // Input: nums = [1,2,2,3,3,4], k = 2
  //
  // Output: 6
  //
  // Explanation:
  //
  // nums changes to [-1, 0, 1, 2, 3, 4] after performing operations on the first four elements.
  //
  // Example 2:
  //
  // Input: nums = [4,4,4,4], k = 1
  //
  // Output: 3
  //
  // Explanation:
  //
  // By adding -1 to nums[0] and 1 to nums[1], nums changes to [3, 5, 4, 4].
  //
  printf ("\n\n");


  Res = maxDistinctElements (nums1, sizeof (nums1) / sizeof (char *), 2);
  if (Res == 6) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 6, Res);
  }

  Res = maxDistinctElements (nums2, sizeof (nums2) / sizeof (char *), 1);
  if (Res == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Res);
  }

  return 0;
}
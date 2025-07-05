#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)b - *(int *)a;
}
//
// Given an array of integers arr, a lucky integer is an integer that has a frequency in the array equal to its value.
//
// Return the largest lucky integer in the array. If there is no lucky integer return -1.
//
// Constraints:
//
// 1 <= arr.length <= 500
// 1 <= arr[i] <= 500
//
// Runtime  3    ms  Beats  33.33%
// Memory   8.39 MB  Beats 85.42%
//
int findLucky(int* arr, int arrSize) {
  int  Cnt;
  int  Index;

  qsort (arr, arrSize, sizeof (int), cmp);

  Cnt = 1;
  for (Index = 1; Index < arrSize; Index++) {
    if (arr[Index] != arr[Index - 1]) {
      if (Cnt == arr[Index - 1]) {
        return Cnt;
      }
      Cnt = 1;
    } else {
      Cnt++;
    }
  }
  if (Cnt == arr[arrSize - 1]) {
    return Cnt;
  }

  return -1;
}
#endif
//
// Given an array of integers arr, a lucky integer is an integer that has a frequency in the array equal to its value.
//
// Return the largest lucky integer in the array. If there is no lucky integer return -1.
//
// Constraints:
//
// 1 <= arr.length <= 500
// 1 <= arr[i] <= 500
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.75 MB  Beats  46.87%
//
int findLucky(int* arr, int arrSize) {
  //
  // Check the constraints, this max length and max value is 500,  just use a 501 size array to record it.
  //
  int  Record[501] = {0};
  int  Index;

  for (Index = 0; Index < arrSize; Index++) {
    Record[arr[Index]]++;
  }
  for (Index = 500; Index > 0; Index--) {
    if (Record[Index] == Index) {
      return Index;
    }
  }
  return -1;
}

int
main (
  void
  )
{
  int nums1[] = {2,2,3,4};
  int nums2[] = {1,2,2,3,3,3};
  int nums3[] = {2,2,2,3,3};
  int Result;
  //
  //Example 1:
  //
  //Input: arr = [2,2,3,4]
  //Output: 2
  //Explanation: The only lucky number in the array is 2 because frequency[2] == 2.
  //Example 2:
  //
  //Input: arr = [1,2,2,3,3,3]
  //Output: 3
  //Explanation: 1, 2 and 3 are all lucky numbers, return the largest of them.
  //Example 3:
  //
  //Input: arr = [2,2,2,3,3]
  //Output: -1
  //Explanation: There are no lucky numbers in the array.
  //

  Result = findLucky (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 2) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = findLucky (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 3) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  Result = findLucky (nums3, sizeof (nums3) / sizeof (int));
  if (Result == -1) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", -1, Result);
  }

}
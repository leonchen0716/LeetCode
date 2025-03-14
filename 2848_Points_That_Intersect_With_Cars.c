#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// You are given a 0-indexed 2D integer array nums representing the coordinates of the cars parking on a number line.
// For any index i, nums[i] = [starti, endi] where starti is the starting point of the ith car and endi is the ending point of the ith car.
//
// Return the number of integer points on the line that are covered with any part of a car.
//
// Constraints:
//
// 1 <= nums.length <= 100
// nums[i].length == 2
// 1 <= starti <= endi <= 100
//
// Runtime  0 ms        Beats 100.00%
// Memory   10.69 MB    Beats 35.71%
//
//
int numberOfPoints(int** nums, int numsSize, int* numsColSize) {
  int Cars[102] = {0};
  int Index;
  int Min;
  int Max;
  int Result;

  //
  // Using line sweep algorithm:
  // 1. Fill the cars change. Note: the end is included so decrease the car at next index.
  // 2. Remove the first index has car and last index car and then we can use this information to
  //    reduce some check.
  //
  Min = 101;
  Max = 1;
  for (Index = 0; Index < numsSize; Index++) {
    if (Min > nums[Index][0]) {
      Min = nums[Index][0];
    }
    if (Max < nums[Index][1] + 1) {
      Max = nums[Index][1] + 1;
    }
    Cars[nums[Index][0]]++;
    Cars[nums[Index][1] + 1]--;
  }

  Result = 0;
  for (Index = Min; Index <= Max; Index++) {
    Cars[Index] += Cars[Index - 1];
    if (Cars[Index] != 0) {
      Result++;
    }
  }
  return Result;

}


int
main (
  void
  )
{
  int Number;
  int Cols;
  int Index;
  int Logs1[2][2] = {{1,3},{5,8}};
  int Logs2[3][2] = {{3,6},{1,5},{4,7}};
  int **Logs;


  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = numberOfPoints ((int **)Logs, 2, &Cols);
  if (Number == 7) {
    printf ("The nubmer of pointers are %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of pointers are %d and result is failed. The result should be 7.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  Number = numberOfPoints ((int **)Logs, 3, &Cols);
  if (Number == 7) {
    printf ("The nubmer of pointers are %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of pointers are %d and result is failed. The result should be 7.\n", Number);
  }
}
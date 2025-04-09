#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

// 
// You are given an integer array nums and an integer k.
// 
// An integer h is called valid if all values in the array that are strictly greater than h are identical.
// 
// For example, if nums = [10, 8, 10, 8], a valid integer is h = 9 because all nums[i] > 9 are equal to 10, but 5 is not a valid integer.
// 
// You are allowed to perform the following operation on nums:
// 
// Select an integer h that is valid for the current values in nums.
// For each index i where nums[i] > h, set nums[i] to h.
// Return the minimum number of operations required to make every element in nums equal to k. If it is impossible to make all elements equal to k, return -1.
//   
// 1 <= nums.length <= 100 
// 1 <= nums[i] <= 100
// 1 <= k <= 100
// 
// 
// Runtime    3    ms      Beats  90.00%
// Memory     9.71 MB      Beats  50.00%
// 
// 
int minOperations(int* nums, int numsSize, int k) {
  int Record[101] = {0};  
  int OverKCnt;
  int Index;

  OverKCnt = 0;
  for (Index = 0; Index < numsSize; Index++) {  
    if (nums[Index] < k) {
      return -1;
    } else if (nums[Index] > k) {
      if (Record[nums[Index]] == 0) {
        OverKCnt++;
      }
      Record[nums[Index]]++;
    }  
  }   
  return OverKCnt;
}


int
main (
  void
  )
{
  int  Result;
  int  Logs1[5] =   {5,2,5,4,5};
  int  Logs2[3] =   {2,1,2};
  int  Logs3[4] =   {9,7,5,3};  
  //  
  //  Example 1:
  //  
  //  Input: nums = [5,2,5,4,5], k = 2
  //  
  //  Output: 2
  //  
  //  Explanation:
  //  
  //  The operations can be performed in order using valid integers 4 and then 2.
  //  
  //  Example 2:
  //  
  //  Input: nums = [2,1,2], k = 2
  //  
  //  Output: -1
  //  
  //  Explanation:
  //  
  //  It is impossible to make all the values equal to 2.
  //  
  //  Example 3:
  //  
  //  Input: nums = [9,7,5,3], k = 1
  //  
  //  Output: 4
  //  
  //  Explanation:
  //  
  //  The operations can be performed using valid integers in the order 7, 5, 3, and 1.
  //
  printf ("\n\n");

  Result = minOperations (Logs1, sizeof (Logs1) / sizeof (int), 2);
  if (Result == 2) {
    printf ("The minimum operation is 2 and result is passed.\n");
  } else {
    printf ("The minimum operation is 2 but the result is %d so it is failed.\n", Result);
  }

  Result = minOperations (Logs2, sizeof (Logs2) / sizeof (int), 2);
  if (Result == -1) {
    printf ("The minimumOperations is -1 and result is passed.\n");
  } else {
    printf ("The minimum operation is -1 but the result is %d so it is failed.\n", Result);
  }

  Result = minOperations (Logs3, sizeof (Logs3) / sizeof (int), 1);
  if (Result == 4) {
    printf ("The minimumOperations is 4 and result is passed.\n");
  } else {
    printf ("The minimum operation is 4 but the result is %d so it is failed.\n", Result);
  }
  
  return 0;
}
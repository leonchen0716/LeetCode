#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
//You are given a binary array nums.
//
//You can do the following operation on the array any number of times (possibly zero):
//
//Choose any 3 consecutive elements from the array and flip all of them.
//Flipping an element means changing its value from 0 to 1, and from 1 to 0.
//
//Return the minimum number of operations required to make all elements in nums equal to 1. If it is impossible, return -1.
//  
//Constraints:
//
//3 <= nums.length <= 105
//0 <= nums[i] <= 1
//
int minOperations(int* nums, int numsSize) {
  int  Index;
  int  Result;
  
  //
  // Using Greedy algorithm here. 
  // In fact, it's hard to figure out the suitable situation to use Greedy.
  // Normally, if I have no idea which algorithm should be used, it will try Greedy.
  //
  Result = 0;
  for (Index = 0; Index < numsSize - 2; Index++) {
    if (nums[Index] == 0) {
      Result++;
      nums[Index]     = nums[Index]     == 0 ? 1 : 0;
      nums[Index + 1] = nums[Index + 1] == 0 ? 1 : 0;
      nums[Index + 2] = nums[Index + 2] == 0 ? 1 : 0;
    }     
  }
  return (nums[numsSize - 2] != 0 && nums[numsSize - 1] != 0) ?  Result : -1;
}

int
main (
  void
  )
{
  int  Result;
  int  Logs1[6] = {0,1,1,1,0,0};
  int  Logs2[5] = {0,1,1,1};

  //Example 1:
  //
  //Input: nums = [0,1,1,1,0,0]
  //
  //Output: 3
  //
  //Explanation:
  //We can do the following operations:
  //
  //Choose the elements at indices 0, 1 and 2. The resulting array is nums = [1,0,0,1,0,0].
  //Choose the elements at indices 1, 2 and 3. The resulting array is nums = [1,1,1,0,0,0].
  //Choose the elements at indices 3, 4 and 5. The resulting array is nums = [1,1,1,1,1,1].
  //Example 2:
  //
  //Input: nums = [0,1,1,1]
  //
  //Output: -1
  //
  //Explanation:
  //It is impossible to make all elements equal to 1.


  printf ("\n\n");

  Result = minOperations (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 3) {
    printf ("The minimum operation is 3 and result is passed.\n");
  } else {
    printf ("The minimum operation is 3 but the result is %d so it is failed.\n", Result);
  }

  Result = minOperations (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == -1) {
    printf ("It's impossible to convert all bits to 1 and result is passed.\n");
  } else {
    printf ("It's impossible to convert all bits to 1 but the reuslt is %d so the result is passed.\n", Result);
  }
}
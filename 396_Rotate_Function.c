#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// You are given an integer array nums of length n.
//
// Assume arrk to be an array obtained by rotating nums by k positions clock-wise. We define the rotation function F on nums as follow:
//
// F(k) = 0 * arrk[0] + 1 * arrk[1] + ... + (n - 1) * arrk[n - 1].
// Return the maximum value of F(0), F(1), ..., F(n-1).
//
// The test cases are generated so that the answer fits in a 32-bit integer.
//
// Runtime: 136 ms
// Memory Usage: 13.5 MB
//
int maxRotateFunction(int* nums, int numsSize){
  int  AllSum;
  int  Max;
  int  Index;
  int  Temp;
  //
  //  F (0) =     0 * a[0] + 1 * a[1] + 2 * a[2] + .....        + (n - 2) * a[n - 2] + (n - 1) * a[n - 1]
  //  F (1) =     1 * a[0] + 2 * a[1] + 3 * a[2] + .....        + (n - 1) * a[n - 2] +   0     * a[n - 1]
  //  ...
  //  F (n - 1 ) = (n - 1) * a[0] + 0 * a[1] + 1 * a[2] + ..... + (n - 3) * a[n - 2] +   (n - 2)    * a[n - 1]
  //
  //  F(1) - F(0) = a[0] + ....+ a[n - 1)  - n * a[n -1]
  //  F(1) = F(0) + (a[0] +...+ a[ n - 1]) - n * a[n -1]
  //  F(k) = F(k -1) + (a[0] +...+ a[ n - 1]) - n * a[n - k]
  //
  AllSum = 0;
  Temp   = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Temp   += Index * nums[Index];
    AllSum += nums[Index];
  }
  Max = Temp;;
  for (Index = numsSize - 1; Index > 0; Index--) {
    Temp = Temp + AllSum - numsSize * nums[Index];
    if (Temp > Max) {
      Max = Temp;
    }
  }
  return Max;
}
//
//  Example 1:
//
//  Input: nums = [4,3,2,6]
//  Output: 26
//  Explanation:
//  F(0) = (0 * 4) + (1 * 3) + (2 * 2) + (3 * 6) = 0 + 3 + 4 + 18 = 25
//  F(1) = (0 * 6) + (1 * 4) + (2 * 3) + (3 * 2) = 0 + 4 + 6 + 6 = 16
//  F(2) = (0 * 2) + (1 * 6) + (2 * 4) + (3 * 3) = 0 + 6 + 8 + 9 = 23
//  F(3) = (0 * 3) + (1 * 2) + (2 * 6) + (3 * 4) = 0 + 2 + 12 + 12 = 26
//  So the maximum value of F(0), F(1), F(2), F(3) is F(3) = 26.
//  Example 2:
//
//  Input: nums = [100]
//  Output: 0
//
void
main (
  void
  )
{
  int  Num1[4] = {4,3,2,6};
  int  Num2[1] = {100};
  printf ("maxRotateFunction %d\n", maxRotateFunction (Num1, 4));
  printf ("maxRotateFunction %d\n", maxRotateFunction (Num2, 1));

}




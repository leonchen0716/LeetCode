#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"



int GetGroupNum (int  Num) {
  int  Result;
  int  Index;

  Result = 0;

  while (Num != 0) {
    Result += Num % 10;
    Num /= 10;
  }
  return Result;
}
//
//You are given an integer n.
//
//Each number from 1 to n is grouped according to the sum of its digits.
//
//Return the number of groups that have the largest size.
//
//Constraints:
//
//1 <= n <= 10^4
//
int countLargestGroup(int n) {
  int Record[36] = {0};
  int Max;
  int Index;
  int GroupNum;
  int Result;
  //
  // observartion:
  // n < 10
  // result is n
  // n > 10 && n < 100
  // (n % 10) + 1;
  // 23 is 4
  // [1, 10], [2, 11, 20], [3, 12, 21], [4, 13, 22], [5, 14, 23].... [9, 18]
  // n > 100 && n < 1000
  // [1, 10, 100], .......
  //
  // No Idea, just use brute force to do this.
  //
  Max = 0;
  for (Index = 1; Index <= n; Index++) {
    GroupNum = GetGroupNum (Index);
    Record[GroupNum - 1]++;
    if (Max < Record[GroupNum - 1]) {
      Max = Record[GroupNum - 1];
    }
  }
  Result = 0;

  for (Index = 0; Index < 36; Index++) {
    if (Record[Index] == Max) {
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
  int         Result;
//  int         Logs1[3] =   {1,-3,4};
//  int         Logs2[5] =   {3,-4,5,1,-2};
//  int         Logs3[3] =   {4,-7,2};
  //
  //  Example 1:
  //
  //  Input: n = 13
  //  Output: 4
  //  Explanation: There are 9 groups in total, they are grouped according sum of its digits of numbers from 1 to 13:
  //  [1,10], [2,11], [3,12], [4,13], [5], [6], [7], [8], [9].
  //  There are 4 groups with largest size.
  //  Example 2:
  //
  //  Input: n = 2
  //  Output: 2
  //  Explanation: There are 2 groups [1], [2] of size 1.
  //

  printf ("\n\n");

  Result = countLargestGroup (13);
  if (Result == 4) {
    printf ("The countLargestGroup of 13 is 4 and result is passed.\n");
  } else {
    printf ("The countLargestGroup of 13 is 4 but the result is %d so it is failed.\n", Result);
  }
  Result = countLargestGroup (2);
  if (Result == 2) {
    printf ("The countLargestGroup of 2 is 2 and result is passed.\n");
  } else {
    printf ("The countLargestGroup of 2 is 2 but the result is %d so it is failed.\n", Result);
  }


}
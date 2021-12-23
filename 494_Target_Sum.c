#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
#if 0
int Dfs (int *nums, int numsSize, int Index, int Sum, int target, int Total, int **Record) {
  int Add;
  int Sub;

  if (Index == numsSize) {
    if (Sum == target) {
      return 1;
    } else {
      return 0;
    }
  }
  if (Record[Index][Sum + Total] != INT_MIN) {
    return Record[Index][Sum + Total];
  }
  Add = Dfs (nums, numsSize, Index + 1, Sum + nums[Index], target, Total, Record);
  Sub = Dfs (nums, numsSize, Index + 1, Sum - nums[Index], target, Total, Record);
  Record[Index][Sum + Total] = Add + Sub;

  return Record[Index][Sum + Total];
}
//
// You are given an integer array nums and an integer target.
//
// You want to build an expression out of nums by adding one of the symbols '+' and '-'
// before each integer in nums and then concatenate all the integers.
//
// For example, if nums = [2, 1], you can add a '+' before 2 and a '-' before 1 and concatenate
// them to build the expression "+2-1".
// Return the number of different expressions that you can build, which evaluates to target.
//
// Runtime: 20 ms
// Memory Usage: 18.3 MB
//
int findTargetSumWays(int* nums, int numsSize, int target){
  int     **Record;
  int     Row;
  int     Col;
  int     ColSize;
  int     Count;
  int     Total;


  //
  // Standard DFS (backtracking) + memoization
  //
  Total = 0;
  for (Row = 0; Row < numsSize; Row++) {
    Total += nums[Row];
  }

  Record = malloc (numsSize * sizeof (int *));
  ColSize = 2 * Total + 1;
  for (Row = 0; Row < numsSize; Row++) {
    Record[Row] = malloc (ColSize * sizeof (int));
    for (Col = 0; Col < ColSize; Col++) {
      Record[Row][Col] = INT_MIN;
    }
  }
  Count = Dfs (nums, numsSize, 0, 0, target, Total, Record);

  for (Row = 0; Row < numsSize; Row++) {
    free (Record[Row]);
  }
  free (Record);
  return Count;
}
#endif
#if 0
//
// You are given an integer array nums and an integer target.
//
// You want to build an expression out of nums by adding one of the symbols '+' and '-'
// before each integer in nums and then concatenate all the integers.
//
// For example, if nums = [2, 1], you can add a '+' before 2 and a '-' before 1 and concatenate
// them to build the expression "+2-1".
// Return the number of different expressions that you can build, which evaluates to target.
//
// Runtime: 8 ms
// Memory Usage: 7.5 MB
//
int findTargetSumWays(int* nums, int numsSize, int target){
  int     *Dp;
  int     *Next;
  int     *Temp;
  int     Row;
  int     Col;
  int     ColSize;
  int     Count;
  int     Total;

  //
  // Refer the solution from https://leetcode.com/problems/target-sum/discuss/97335/Short-Java-DP-Solution-with-Explanation
  // the idea can be refer to 494_Target_Sum_Solution2.png
  //
  Total = 0;
  for (Row = 0; Row < numsSize; Row++) {
    Total += nums[Row];
  }
  if (target > Total || target < -Total) {
    return 0;
  }

  ColSize = 2 * Total + 1;
  Dp   = calloc (ColSize, sizeof (int));
  Next = calloc (ColSize, sizeof (int));
  Dp[Total] = 1;

  for (Row = 0; Row < numsSize; Row++) {
    for (Col = 0; Col < ColSize; Col++) {
      if (Dp[Col] != 0) {
        Next[Col + nums[Row]] += Dp[Col];
        Next[Col - nums[Row]] += Dp[Col];
      }
    }
    //
    // Swap buffer and set Next = 0.
    //
    Temp = Dp;
    Dp = Next;
    Next = Temp;
    memset (Next, 0, ColSize * sizeof (int));
  }
  Count = Dp[Total + target];
  free (Dp);
  free (Next);
  return Count;
}
#endif

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#if 1
//
// You are given an integer array nums and an integer target.
//
// You want to build an expression out of nums by adding one of the symbols '+' and '-'
// before each integer in nums and then concatenate all the integers.
//
// For example, if nums = [2, 1], you can add a '+' before 2 and a '-' before 1 and concatenate
// them to build the expression "+2-1".
// Return the number of different expressions that you can build, which evaluates to target.
//
// Runtime: 4 ms
// Memory Usage: 6 MB
//
int findTargetSumWays(int* nums, int numsSize, int target){
  int     *Dp;
  int     Index;
  int     Index2;
  int     TotalPositive;
  int     Count;
  int     Total;


  //
  //  Refer the solution from
  //  https://leetcode.com/problems/target-sum/discuss/97334/Java-(15-ms)-C%2B%2B-(3-ms)-O(ns)-iterative-DP-solution-using-subset-sum-with-explanation
  //  sum(P) - sum(N) = target
  //  sum(P) + sum(N) + sum(P) - sum(N) = target + sum(P) + sum(N)
  //  2 * sum(P) = target + sum(nums)
  //  sum(p)  = (target + sum(nums)) / 2
  //
  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
  }
  if (target > Total || target < -Total || (Total + target) % 2 != 0) {
    return 0;
  }

  TotalPositive = (Total + target) / 2;
  Dp   = calloc (TotalPositive + 1, sizeof (int));
  Dp[0] = 1;

  for (Index = 0; Index < numsSize; Index++) {
    for (Index2 =  TotalPositive; Index2 >= nums[Index]; Index2--) {
      Dp[Index2] += Dp[Index2 - nums[Index]];
    }
  }
  Count = Dp[TotalPositive];
  free (Dp);

  return Count;
}
#endif

//
// Example 1:
//
// Input: nums = [1,1,1,1,1], target = 3
// Output: 5
// Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
// -1 + 1 + 1 + 1 + 1 = 3
// +1 - 1 + 1 + 1 + 1 = 3
// +1 + 1 - 1 + 1 + 1 = 3
// +1 + 1 + 1 - 1 + 1 = 3
// +1 + 1 + 1 + 1 - 1 = 3
// Example 2:
//
// Input: nums = [1], target = 1
// Output: 1
//
void
main (
  void
  )
{
  int Nums1[5] = {1,1,1,1,1};
  int Nums2[1] = {1};

  printf ("The findTargetSumWays is %d\n", findTargetSumWays (Nums1, 5, 3));
  printf ("The findTargetSumWays is %d\n", findTargetSumWays (Nums2, 1, 1));
  printf ("The findTargetSumWays is %d\n", findTargetSumWays (Nums2, 1, 2));


}




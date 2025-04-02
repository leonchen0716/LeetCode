#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#if 0
void
GetMaxLeftMinRight (int* nums, int numsSize, int *MaxLeft, int *MinRight) {
  int Left;
  int Right;
  int MaxLeftValue;  
  int MaxDiff;

  Left          = 0; 
  MaxLeftValue  = nums[Left];
  for (Index = 1; Index < numsSize; Index++) {
    if (MaxDiff < MaxLeft - nums[Index]) {
      MaxDiff = MaxLeft - nums[Index];
      Right   = Index;
    }
    if (MaxLeft < nums[Index]) {
       if (Left < Right) {
        MaxLeftValue  = nums[Left];
      }    
      Left          = Index;
 
    }
  }
  

//  for (Left = 0; Left < numsSize - 1; Left++) {
//    for (Right = Left + 1; Right < numsSize; Right++) {
//      if (MaxDiff < nums[Left] - nums[Right]) {
//        MaxDiff = nums[Left] - nums[Right];
//        *MaxLeft  = Left;
//        *MinRight = Right;
//      } 
//    }
//  }
} 
// 
// You are given a 0-indexed integer array nums.
// 
// Return the maximum value over all triplets of indices (i, j, k) such that i < j < k. If all such triplets have a negative value, return 0.
// 
// The value of a triplet of indices (i, j, k) is equal to (nums[i] - nums[j]) * nums[k].
// 
// Constraints:
// 
// 3 <= nums.length <= 100
// 1 <= nums[i] <= 10^6
//
// Runtime  0    ms   Beats  100.00%
// Memory   8.94 MB   Beats  19.77%
//
long long maximumTripletValue(int* nums, int numsSize) {
  long long   MaxResult;
  int         MaxLeftIndex;
  int         MinRightIndex;
  long long   MaxValue; 
  long long   LeftSubRight;
  int         Index;
  
  GetMaxLeftMinRight (nums, numsSize - 1, &MaxLeftIndex, &MinRightIndex);
  LeftSubRight = (long long)nums[MaxLeftIndex] - (long long)nums[MinRightIndex];
  if (LeftSubRight <= 0) {
    return 0;
  }  
  
  MaxResult = -1;
  MaxValue = -1;
  for (Index = numsSize - 1; Index > 1; Index--) {
    if (MaxValue < nums[Index]) {
      MaxValue = nums[Index];
    }
    if (Index - 1 <= MinRightIndex) {
      GetMaxLeftMinRight (nums, Index, &MaxLeftIndex, &MinRightIndex); 
      LeftSubRight = (long long)nums[MaxLeftIndex] - (long long)nums[MinRightIndex];   
    }
    if (MaxResult < MaxValue * LeftSubRight) {
      MaxResult = MaxValue * LeftSubRight;
    }
  } 
  
  return MaxResult; 
}
#endif 
#if 0
// 
// You are given a 0-indexed integer array nums.
// 
// Return the maximum value over all triplets of indices (i, j, k) such that i < j < k. If all such triplets have a negative value, return 0.
// 
// The value of a triplet of indices (i, j, k) is equal to (nums[i] - nums[j]) * nums[k].
// 
// Constraints:
// 
// 3 <= nums.length <= 100
// 1 <= nums[i] <= 10^6
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.99 MB  Beats  19.77%
//
long long maximumTripletValue(int* nums, int numsSize) {
  long long Result;
  long long Value;
  int       Left;
  int       Right;
  int       LeftMax;
  int       RightMax;
  int       PreLeft;
  
  Result   = 0;
  RightMax = nums[numsSize - 1];
  PreLeft  = numsSize;
  for (Right = numsSize - 1; Right > 1; Right--) {    
    if (RightMax < nums[Right]) {
      RightMax = nums[Right];
    } else {
      //
      // Skip value doesn't change case to improve performance.
      //
      if (PreLeft < Right) {
        continue; 
      }
    }
    LeftMax = nums[0];
    for (Left = 1; Left < Right; Left++) {
      Value = (long long)(LeftMax - nums[Left]) * (long long)RightMax;
      if (Result < Value) {        
        Result = Value;
        PreLeft = Left;
      }
      if (LeftMax < nums[Left]) {
        LeftMax = nums[Left];
      }
    }    
  }   
  return Result;
}
#endif

#define MAX(a,b) ((a) > (b)) ? (a) : (b)
// 
// You are given a 0-indexed integer array nums.
// 
// Return the maximum value over all triplets of indices (i, j, k) such that i < j < k. If all such triplets have a negative value, return 0.
// 
// The value of a triplet of indices (i, j, k) is equal to (nums[i] - nums[j]) * nums[k].
// 
// Constraints:
// 
// 3 <= nums.length <= 100
// 1 <= nums[i] <= 10^6
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.99 MB  Beats  19.77%
//
long long maximumTripletValue(int* nums, int numsSize) {
  long long Result;
  int       Index;
  int       MaxA;
  int       MaxAB;
  
  //
  // Refer to https://leetcode.com/problems/maximum-value-of-an-ordered-triplet-i/solutions/6581840/maximum-value-of-an-ordered-triplet-i/?envType=daily-question&envId=2025-04-02
  // and use method 4 to implement solution.
  //
  
  Result   = 0;
  MaxA     = 0;
  MaxAB    = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Result < (long long)MaxAB * (long long)nums[Index]) {
      Result = (long long)MaxAB * (long long)nums[Index];
    }
    if (MaxAB < MaxA - nums[Index]) {
      MaxAB = MaxA - nums[Index];
    }
    if (MaxA < nums[Index]) {
      MaxA = nums[Index];
    }
  }
  return Result; 
}

int
main (
  void
  )
{
  int  Result;
  int  Logs1[5] =   {12,6,1,2,7};
  int  Logs2[5] =   {1,10,3,4,19};
  int  Logs3[3] =   {1,2,3};  
  int  Logs4[13] =  {8,6,3,13,2,12,19,5,19,6,10,11,9};
  int  Logs5[15] =  {6,11,12,12,7,9,2,11,12,4,19,14,16,8,16};
  // 
  // Example 1:
  // 
  // Input: nums = [12,6,1,2,7]
  // Output: 77
  // Explanation: The value of the triplet (0, 2, 4) is (nums[0] - nums[2]) * nums[4] = 77.
  // It can be shown that there are no ordered triplets of indices with a value greater than 77. 
  // Example 2:
  // 
  // Input: nums = [1,10,3,4,19]
  // Output: 133
  // Explanation: The value of the triplet (1, 2, 4) is (nums[1] - nums[2]) * nums[4] = 133.
  // It can be shown that there are no ordered triplets of indices with a value greater than 133.
  // Example 3:
  // 
  // Input: nums = [1,2,3]
  // Output: 0
  // Explanation: The only ordered triplet of indices (0, 1, 2) has a negative value of (nums[0] - nums[1]) * nums[2] = -3. Hence, the answer would be 0.
  // 

  printf ("\n\n");

  Result = maximumTripletValue (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 77) {
    printf ("The maximumTripletValue is 77 and result is passed.\n");
  } else {
    printf ("The minimum operation is 77 but the result is %d so it is failed.\n", Result);
  }

  Result = maximumTripletValue (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 133) {
    printf ("The maximumTripletValue is 133 and result is passed.\n");
  } else {
    printf ("The minimum operation is 133 but the result is %d so it is failed.\n", Result);
  }


  Result = maximumTripletValue (Logs3, sizeof (Logs3) / sizeof (int));
  if (Result == 0) {
    printf ("The maximumTripletValue is 0 and result is passed.\n");
  } else {
    printf ("The minimum operation is 0 but the result is %d so it is failed.\n", Result);
  }

  Result = maximumTripletValue (Logs4, sizeof (Logs4) / sizeof (int));
  if (Result == 266) {
    printf ("The maximumTripletValue is 266 and result is passed.\n");
  } else {
    printf ("The minimum operation is 266 but the result is %d so it is failed.\n", Result);
  }
  Result = maximumTripletValue (Logs5, sizeof (Logs5) / sizeof (int));
  if (Result == 190) {
    printf ("The maximumTripletValue is 190 and result is passed.\n");
  } else {
    printf ("The minimum operation is 190 but the result is %d so it is failed.\n", Result);
  }
}
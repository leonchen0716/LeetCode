#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
// 
// Given an array of integers arr, and three integers a, b and c. You need to find the number of good triplets.
// 
// A triplet (arr[i], arr[j], arr[k]) is good if the following conditions are true:
// 
// 0 <= i < j < k < arr.length
// |arr[i] - arr[j]| <= a
// |arr[j] - arr[k]| <= b
// |arr[i] - arr[k]| <= c
// Where |x| denotes the absolute value of x.
// 
// Return the number of good triplets.
// 
// 3 <= arr.length <= 100
// 0 <= arr[i] <= 1000
// 0 <= a, b, c <= 1000
// 
// Runtime  7 ms      Beats   90.36%
// Memory   8.20 MB   Beats   61.04%
// 
int countGoodTriplets(int* arr, int arrSize, int a, int b, int c){
  int  Left;
  int  Middle;
  int  Right;
  int  Result;
  
  Result = 0;
  for (Left = 0; Left < arrSize - 2; Left++) {
    for (Middle = Left + 1; Middle < arrSize - 1; Middle++) {
      if (abs (arr[Left] - arr[Middle]) > a) {
        continue;
      }
      for (Right = Middle + 1; Right < arrSize; Right++) {
        if (abs (arr[Middle] - arr[Right]) > b || abs (arr[Left] - arr[Right]) > c) {
          continue;
        }
        Result++;
      }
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
  int  Logs1[6] =   {3,0,1,1,9,7};
  int  Logs2[5] =   {1,1,2,2,3};

  //  
  //  Example 1:
  //  
  //  Input: arr = [3,0,1,1,9,7], a = 7, b = 2, c = 3
  //  Output: 4
  //  Explanation: There are 4 good triplets: [(3,0,1), (3,0,1), (3,1,1), (0,1,1)].
  //  Example 2:
  //  
  //  Input: arr = [1,1,2,2,3], a = 0, b = 0, c = 1
  //  Output: 0
  //  Explanation: No triplet satisfies all conditions.
  //
  printf ("\n\n");

  Result = countGoodTriplets (Logs1, sizeof (Logs1) / sizeof (int), 7, 2, 3);
  if (Result == 4) {
    printf ("The countGoodTriplets is 4 and result is passed.\n");
  } else {
    printf ("The countGoodTriplets is 4 but the result is %d so it is failed.\n", Result);
  }
  
  Result = countGoodTriplets (Logs2, sizeof (Logs2) / sizeof (int), 0, 0, 1);
  if (Result == 0) {
    printf ("The countGoodTriplets is 0 and result is passed.\n");
  } else {
    printf ("The countGoodTriplets is 0 but the result is %d so it is failed.\n", Result);
  }

}
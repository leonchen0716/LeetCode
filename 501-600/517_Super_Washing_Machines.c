#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
//
// You have n super washing machines on a line. Initially, each washing machine has some dresses or is empty.
//
// For each move, you could choose any m (1 <= m <= n) washing machines, and pass one dress of each washing
// machine to one of its adjacent washing machines at the same time.
//
// Given an integer array machines representing the number of dresses in each washing machine from left to
// right on the line, return the minimum number of moves to make all the washing machines have the same number
// of dresses. If it is not possible to do it, return -1
//
int findMinMoves(int* machines, int machinesSize){
  //
  // Refer to the solution from links below:
  // https://leetcode.com/problems/super-washing-machines/discuss/99177/Very-intuitive-O(n)-solution
  // https://leetcode.com/problems/super-washing-machines/discuss/654317/Explanation-(proof)-of-why-the-solution-works
  //
  // The idea is once all of thasks are done, all of the dress will be put in every machine with the same amount.
  // 1. If the total amount of dress cannot be divided by machine count, it must return -1
  // 2. If we want to complete this task, we need move some dress from left to right and right to left.
  //    To get the maximum amount of the left to fight + right to left is the answer.
  //
  int  Sum;
  int  Avg;
  int  *LeftSum;
  int  *RightSum;
  int  ExpectLeft;
  int  ExpectRight;
  int  Left;
  int  Right;
  int  Index;
  int  Result;

  Sum = 0;
  for (Index = 0; Index < machinesSize; Index++) {
    Sum += machines[Index];
  }

  if (Sum % machinesSize != 0) {
    return -1;
  }
  Avg = Sum / machinesSize;
//  printf ("The Avg is %d\n", Avg);
  LeftSum = malloc (machinesSize * sizeof (int));
  RightSum = malloc (machinesSize * sizeof (int));

  LeftSum[0] = 0;
  for (Index = 1; Index < machinesSize; Index++) {
    LeftSum[Index] = LeftSum[Index - 1] + machines[Index - 1];
  }
  RightSum[machinesSize - 1] = 0;
  for (Index = machinesSize - 2; Index >= 0 ; Index--) {
    RightSum[Index] = RightSum[Index + 1] + machines[Index + 1];
  }
//  PrintArray (LeftSum, machinesSize);
//  PrintArray (RightSum, machinesSize);
  Result = 0;
  for (Index = 0; Index < machinesSize; Index++) {
    Right = 0;
    Left  = 0;
    ExpectLeft   = Index * Avg;
    ExpectRight  = (machinesSize - Index - 1) * Avg;
//    printf ("ExpectLeft  is %d,  LeftSum[%d]  is %d\n",  ExpectLeft, Index, LeftSum[Index]);
//    printf ("ExpectRight is %d,  RightSum[%d] is %d\n",  ExpectRight, Index, RightSum[Index]);
    if (ExpectLeft > LeftSum[Index]) {
      Left = ExpectLeft - LeftSum[Index];
    }
    if (ExpectRight > RightSum[Index]) {
      Right = ExpectRight - RightSum[Index];
    }
    if (Result < Left + Right) {
      Result = Left + Right;
    }
  }

  free (LeftSum);
  free (RightSum);
  return Result;
}
//
// Example 1:
//
// Input: machines = [1,0,5]
// Output: 3
// Explanation:
// 1st move:    1     0 <-- 5    =>    1     1     4
// 2nd move:    1 <-- 1 <-- 4    =>    2     1     3
// 3rd move:    2     1 <-- 3    =>    2     2     2
// Example 2:
//
// Input: machines = [0,3,0]
// Output: 2
// Explanation:
// 1st move:    0 <-- 3     0    =>    1     2     0
// 2nd move:    1     2 --> 0    =>    1     1     1
// Example 3:
//
// Input: machines = [0,2,0]
// Output: -1
// Explanation:
// It's impossible to make all three washing machines have the same number of dresses.
//
void
main (
  void
  )
{
  int Nums1[3] = {1,0,5};
  int Nums2[3] = {0,3,0};
  int Nums3[3] = {0,2,0};

  printf ("findMinMoves is %d\n", findMinMoves (Nums1, 3));
  printf ("findMinMoves is %d\n", findMinMoves (Nums2, 3));
  printf ("findMinMoves is %d\n", findMinMoves (Nums3, 3));
}



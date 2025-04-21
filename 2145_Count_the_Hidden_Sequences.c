#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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



#if 0
//
// You are given a 0-indexed array of n integers differences, which describes the differences between
// each pair of consecutive integers of a hidden sequence of length (n + 1). More formally, call the
//  hidden sequence hidden, then we have that differences[i] = hidden[i + 1] - hidden[i].
//
// You are further given two integers lower and upper that describe the inclusive range of values
// [lower, upper] that the hidden sequence can contain.
//
// For example, given differences = [1, -3, 4], lower = 1, upper = 6, the hidden sequence is a sequence of
// length 4 whose elements are in between 1 and 6 (inclusive).
//
// [3, 4, 1, 5] and [4, 5, 2, 6] are possible hidden sequences.
// [5, 6, 3, 7] is not possible since it contains an element greater than 6.
// [1, 2, 3, 4] is not possible since the differences are not correct.
// Return the number of possible hidden sequences there are. If there are no possible sequences, return 0.
//
// Constraints:
//
// n == differences.length
// 1 <= n <= 10^5
// -10^5 <= differences[i] <= 10^5
// -10^5 <= lower <= upper <= 10^5
//
int numberOfArrays(int* differences, int differencesSize, int lower, int upper) {
  int   Index;
  int   *Record;
  int   Size;
  int   Left;
  int   Right;
  //
  // TLE....
  //
  Size = upper - lower + 1;
  Record = calloc (Size, sizeof (int));

  for (Index = lower; Index <= upper; Index++) {
    Record[Index - lower] = Index;
  }
//  PrintArray (Record, Size);
  for (Index = 0; Index < differencesSize; Index++) {
    for (Left = 0, Right = 0; Left < Size; Left++) {
      if (Record[Left] + differences[Index] >= lower &&
          Record[Left] + differences[Index] <= upper) {
        Record[Right] =  Record[Left] + differences[Index];
        Right++;
      }
    }
    Size = Right;
//    PrintArray (Record, Size);
  }
  return Size;
}
#endif


#define MAX(a,b) ((a) > (b)) ? (a) : (b)
#define MIN(a,b) ((a) < (b)) ? (a) : (b)
//
// You are given a 0-indexed array of n integers differences, which describes the differences between
// each pair of consecutive integers of a hidden sequence of length (n + 1). More formally, call the
//  hidden sequence hidden, then we have that differences[i] = hidden[i + 1] - hidden[i].
//
// You are further given two integers lower and upper that describe the inclusive range of values
// [lower, upper] that the hidden sequence can contain.
//
// For example, given differences = [1, -3, 4], lower = 1, upper = 6, the hidden sequence is a sequence of
// length 4 whose elements are in between 1 and 6 (inclusive).
//
// [3, 4, 1, 5] and [4, 5, 2, 6] are possible hidden sequences.
// [5, 6, 3, 7] is not possible since it contains an element greater than 6.
// [1, 2, 3, 4] is not possible since the differences are not correct.
// Return the number of possible hidden sequences there are. If there are no possible sequences, return 0.
//
// Constraints:
//
// n == differences.length
// 1 <= n <= 10^5
// -10^5 <= differences[i] <= 10^5
// -10^5 <= lower <= upper <= 10^5
//
// Runtime 0     ms   Beats  100.00%
// Memory  17.58 MB   Beats  83.33%
//

int numberOfArrays(int* differences, int differencesSize, int lower, int upper) {
  int          Index;
  int          Max;
  int          Min;
  long long    Total;

  //
  // Refer to https://leetcode.com/problems/count-the-hidden-sequences/solutions/1709755/javacpython-straight-forward-solution-wi-ob1m/
  //

  Total = 0;
  Max   = 0;
  Min   = 0;

  for (Index = 0; Index < differencesSize; Index++) {
    Total += differences[Index];
    Max = MAX(Max, Total);
    Min = MIN(Min, Total);
  }

  return MAX (0, (upper - lower) - (Max - Min) + 1);
}

int
main (
  void
  )
{
  int         Result;
  int         Logs1[3] =   {1,-3,4};
  int         Logs2[5] =   {3,-4,5,1,-2};
  int         Logs3[3] =   {4,-7,2};
  //
  //  Example 1:
  //
  //  Input: differences = [1,-3,4], lower = 1, upper = 6
  //  Output: 2
  //  Explanation: The possible hidden sequences are:
  //  - [3, 4, 1, 5]
  //  - [4, 5, 2, 6]
  //  Thus, we return 2.
  //  Example 2:
  //
  //  Input: differences = [3,-4,5,1,-2], lower = -4, upper = 5
  //  Output: 4
  //  Explanation: The possible hidden sequences are:
  //  - [-3, 0, -4, 1, 2, 0]
  //  - [-2, 1, -3, 2, 3, 1]
  //  - [-1, 2, -2, 3, 4, 2]
  //  - [0, 3, -1, 4, 5, 3]
  //  Thus, we return 4.
  //  Example 3:
  //
  //  Input: differences = [4,-7,2], lower = 3, upper = 6
  //  Output: 0
  //  Explanation: There are no possible hidden sequences. Thus, we return 0.
  //

  printf ("\n\n");

  Result = numberOfArrays (Logs1, sizeof (Logs1) / sizeof (int), 1, 6);
  if (Result == 2) {
    printf ("The numberOfArrays is 2 and result is passed.\n");
  } else {
    printf ("The numberOfArrays is 2 but the result is %d so it is failed.\n", Result);
  }

  Result = numberOfArrays (Logs2, sizeof (Logs2) / sizeof (int), -4, 5);
  if (Result == 4) {
    printf ("The numberOfArrays is 4 and result is passed.\n");
  } else {
    printf ("The numberOfArrays is 4 but the result is %d so it is failed.\n", Result);
  }

  Result = numberOfArrays (Logs3, sizeof (Logs3) / sizeof (int),3, 6);
  if (Result == 0) {
    printf ("The numberOfArrays is 0 and result is passed.\n");
  } else {
    printf ("The numberOfArrays is 0 but the result is %d so it is failed.\n", Result);
  }

}
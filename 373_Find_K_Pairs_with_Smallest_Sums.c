#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

//
// You are given two integer arrays nums1 and nums2 sorted in ascending order and an integer k.
//
// Define a pair (u, v) which consists of one element from the first array and one element from the second array.
//
// Return the k pairs (u1, v1), (u2, v2), ..., (uk, vk) with the smallest sums.
//
// Runtime: 700 ms
// Memory Usage: 16.2 MB
//
int** kSmallestPairs(int* nums1, int nums1Size, int* nums2, int nums2Size, int k, int* returnSize, int** returnColumnSizes){
  int  Count;
  int  **Return;
  int  Index;
  int  Index1;
  int  *Record;
  int  Sum;
  int  Cur;
  int  Used;

  //
  // Add the code to prevent from overflow
  // Line 18: Char 9: runtime error: signed integer overflow: 70325 * 70324 cannot be represented in type 'int' [solution.c]
  //
  if (nums1Size >= 1000 || nums2Size >= 1000) {
     Count = 1000;
  } else {
     Count = nums1Size * nums2Size;
  }
  if (Count > k) {
    Count = k;
  }
  Return             = (int **)malloc (Count * sizeof (int *));
  *returnColumnSizes = (int *)malloc (Count * sizeof (int));
  for (Index = 0; Index < Count; Index++) {
    Return[Index]               = (int *)malloc (2 * sizeof (int));
    (*returnColumnSizes)[Index] = 2;
  }
  *returnSize = Count;
  Record = (int *)calloc (nums1Size, sizeof (int));

  //
  // No idea how to improve performance.
  // Just using brute force to get frist K smallest pairs.
  // There is a test case has 70325 nums1Size and 70324 nums2Size, it must cause
  // TLE if we parse all of teh pair and then sorting them.
  //
  //
  Used = 0;
  for (Index = 0; Index < Count; Index++) {
    Sum = INT_MAX;
    Cur = 0;
    for (Index1 = 0; Index1 < nums1Size; Index1++) {
      if (Record[Index1] < nums2Size && Sum >= nums1[Index1] + nums2[Record[Index1]]) {
        Cur = Index1;
        Sum = nums1[Index1] + nums2[Record[Index1]];
      }
    }
    Return[Used][0] = nums1[Cur];
    Return[Used][1] = nums2[Record[Cur]];
//    printf ("Cur is %d and Record[Cur] is %d\n", Cur, Record[Cur]);
    Record[Cur]++;
    Used++;
  }
  free (Record);
  return Return;

}
//
// Input: nums1 = [1,7,11], nums2 = [2,4,6], k = 3
// Output: [[1,2],[1,4],[1,6]]
// Explanation: The first 3 pairs are returned from the sequence: [1,2],[1,4],[1,6],[7,2],[7,4],[11,2],[7,6],[11,4],[11,6]
// Example 2:
//
// Input: nums1 = [1,1,2], nums2 = [1,2,3], k = 2
// Output: [[1,1],[1,1]]
// Explanation: The first 2 pairs are returned from the sequence: [1,1],[1,1],[1,2],[2,1],[1,2],[2,2],[1,3],[1,3],[2,3]
// Example 3:
//
// Input: nums1 = [1,2], nums2 = [3], k = 3
// Output: [[1,3],[2,3]]
// Explanation: All possible pairs are returned from the sequence: [1,3],[2,3]
//
void
main (
  void
  )
{
  int  Nums11[3] = {1,7,11};
  int  Nums12[3] = {2,4,6};
  int  Nums21[3] = {1,1,2};
  int  Nums22[3] = {1,2,3};
  int  Nums31[2] = {1,2};
  int  Nums32[1] = {3};
  int  ReturnSize;
  int  *ReturColSize;
  int  **ReturnBuffer;

  ReturnBuffer = kSmallestPairs (Nums11, 3, Nums12, 3, 3, &ReturnSize, &ReturColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturColSize[0]);
  ReturnBuffer = kSmallestPairs (Nums21, 3, Nums22, 3, 2, &ReturnSize, &ReturColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturColSize[0]);
  ReturnBuffer = kSmallestPairs (Nums31, 2, Nums32, 1, 3, &ReturnSize, &ReturColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturColSize[0]);
}




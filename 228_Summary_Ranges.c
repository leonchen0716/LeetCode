#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define   STR_SIZE   25

//
// You are given a sorted unique integer array nums.
//
// Return the smallest sorted list of ranges that cover all the numbers in the array exactly.
// That is, each element of nums is covered by exactly one of the ranges, and there is no
// integer x such that x is in one of the ranges but not in nums.
//
// Each range [a,b] in the list should be output as:
//
// "a->b" if a != b
// "a" if a == b
//
// Input: nums = [0,1,2,4,5,7]
// Output: ["0->2","4->5","7"]
// Explanation: The ranges are:
// [0,2] --> "0->2"
// [4,5] --> "4->5"
// [7,7] --> "7"
//
// Input: nums = [0,2,3,4,6,8,9]
// Output: ["0","2->4","6","8->9"]
// Explanation: The ranges are:
// [0,0] --> "0"
// [2,4] --> "2->4"
// [6,6] --> "6"
// [8,9] --> "8->9"
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char ** summaryRanges(int* nums, int numsSize, int* returnSize) {
  int   Index;
  char  **ReturnBuffer;
  char  *Str;
  int   Len;
  int   Start;

  *returnSize = 0;
  if (numsSize == 0) {
    return NULL;
  }
  ReturnBuffer = (char **)malloc (numsSize * sizeof (char *));

  Start = 0;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (nums[Index] + 1 != nums[Index + 1]) {
      Str = (char *)malloc (STR_SIZE);
      sprintf (Str, "%d", nums[Start]);
      if (Index != Start) {
        Len = strlen (Str);
        Str[Len] = '-';
        Str[Len + 1] = '>';
        sprintf (&Str[Len + 2], "%d", nums[Index]);
      }
      ReturnBuffer[(*returnSize)++] = Str;
      Start = Index + 1;
    }
  }
  Str = (char *)malloc (STR_SIZE);
  sprintf (Str, "%d", nums[Start]);
  if (Index != Start) {
    Len = strlen (Str);
    Str[Len] = '-';
    Str[Len + 1] = '>';
    sprintf (&Str[Len + 2], "%d", nums[Index]);
  }
  ReturnBuffer[(*returnSize)++] = Str;
  return ReturnBuffer;

}

void
PrintArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

int
main (
  void
  )
{
  int   num1s[6] = {0,1,2,4,5,7};
  int   num2s[7] = {0,2,3,4,6,8,9};
  int   num3s[3] = {-10, -9, 13};
  int   ReturnSize;
  char  **ReturnBuffer;

// Input: nums = [0,1,2,4,5,7]
// Output: ["0->2","4->5","7"]
// Explanation: The ranges are:
// [0,2] --> "0->2"
// [4,5] --> "4->5"
// [7,7] --> "7"
//
// Input: nums = [0,2,3,4,6,8,9]
// Output: ["0","2->4","6","8->9"]
// Explanation: The ranges are:
// [0,0] --> "0"
// [2,4] --> "2->4"
// [6,6] --> "6"
// [8,9] --> "8->9"
//

  ReturnBuffer = summaryRanges (num1s, 6, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = summaryRanges (num2s, 7, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = summaryRanges (num3s, 3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}




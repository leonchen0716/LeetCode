#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}



typedef struct {
  int  Value;
  int  Index;
} INFO;


void
PirntInfo (INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d,%3d", matrix[Row].Value, matrix[Row].Index);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return ((INFO *)b)->Value - ((INFO *)a)->Value;
}
//
// You are given an integer array score of size n, where score[i] is the score of the ith athlete in a
// competition. All the scores are guaranteed to be unique.
//
// The athletes are placed based on their scores, where the 1st place athlete has the highest score,
// the 2nd place athlete has the 2nd highest score, and so on. The placement of each athlete determines
// their rank:
//
// The 1st place athlete's rank is "Gold Medal".
// The 2nd place athlete's rank is "Silver Medal".
// The 3rd place athlete's rank is "Bronze Medal".
// For the 4th place to the nth place athlete, their rank is their placement number (i.e., the xth place athlete's rank is "x").
// Return an array answer of size n where answer[i] is the rank of the ith athlete.
//
// Runtime: 16 ms
// Memory Usage: 8.1 MB
//
char ** findRelativeRanks(int* score, int scoreSize, int* returnSize){
  char  **ReturBuffer;
  INFO  *ScoreInfo;
  int   Index;
  int   Offset;

  ReturBuffer = malloc (scoreSize * sizeof (char *));
  for (Index = 0; Index < scoreSize; Index++) {
    ReturBuffer[Index] = malloc (13 * sizeof (char));
  }
  ScoreInfo = malloc (scoreSize * sizeof (INFO));
  for (Index = 0; Index < scoreSize; Index++) {
    ScoreInfo[Index].Value = score[Index];
    ScoreInfo[Index].Index = Index;
  }
  qsort (ScoreInfo, scoreSize, sizeof (INFO), cmp);

  for (Index = 0; Index < scoreSize; Index++) {
    Offset = ScoreInfo[Index].Index;
    if (Index == 0) {
      sprintf (ReturBuffer[Offset], "%s", "Gold Medal");
    } else if (Index == 1) {
      sprintf (ReturBuffer[Offset], "%s", "Silver Medal");
    } else if (Index == 2) {
      sprintf (ReturBuffer[Offset], "%s", "Bronze Medal");
    } else {
      sprintf (ReturBuffer[Offset], "%d", Index + 1);
    }
  }
  free (ScoreInfo);
  *returnSize = scoreSize;
  return ReturBuffer;
}
//
// Example 1:
//
// Input: score = [5,4,3,2,1]
// Output: ["Gold Medal","Silver Medal","Bronze Medal","4","5"]
// Explanation: The placements are [1st, 2nd, 3rd, 4th, 5th].
// Example 2:
//
// Input: score = [10,3,8,9,4]
// Output: ["Gold Medal","5","Bronze Medal","Silver Medal","4"]
// Explanation: The placements are [1st, 5th, 3rd, 2nd, 4th].
//
main (
  void
  )
{
  int    Nums1[5] = {5,4,3,2,1};
  int    Nums2[5] = {10,3,8,9,4};
  int    Nums3[1] = {10};
  int    ReturnSize;
  char   **ReturnBuffer;

  ReturnBuffer = findRelativeRanks (Nums1, 5, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = findRelativeRanks (Nums2, 5, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = findRelativeRanks (Nums3, 1, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
}
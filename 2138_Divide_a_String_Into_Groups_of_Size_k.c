#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}


//
// A string s can be partitioned into groups of size k using the following procedure:
//
// The first group consists of the first k characters of the string, the second group consists of
// the next k characters of the string, and so on. Each element can be a part of exactly one group.
// For the last group, if the string does not have k characters remaining, a character fill is used
//   to complete the group.
// Note that the partition is done so that after removing the fill character from the last group
// (if it exists) and concatenating all the groups in order, the resultant string should be s.
//
// Given the string s, the size of each group k and the character fill, return a string array denoting
// the composition of every group s has been divided into, using the above procedure.
//
// Constraints:
//
// 1 <= s.length <= 100
// s consists of lowercase English letters only.
// 1 <= k <= 100
// fill is a lowercase English letter.
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.45 MB  Beats  31.58%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** divideString(char* s, int k, char fill, int* returnSize) {
  char    **Buffer;
  int     Groups;
  int     Len;
  int     Index;
  int     Remaining;

  //
  // Calculate return size and remaining character at last line.
  //
  Len         = strlen (s);
  Groups      = Len / k;
  Remaining   = 0;
  *returnSize = Groups;
  if (Len % k != 0) {
    Remaining = Len % k;
    (*returnSize)++;
  }

  //
  // file all of no remaining lines.
  //
  Buffer = malloc (*returnSize * sizeof (char *));
  for (Index = 0; Index < Groups; Index++) {
    Buffer[Index] = malloc (k + 1);
    memcpy (Buffer[Index], &s[Index * k], k);
    Buffer[Index][k] = 0;

  }
  //
  // Fill last line if it has remaining characters.
  //
  if (Remaining != 0) {
    Buffer[Groups] = malloc (k + 1);
    memcpy (Buffer[Groups], &s[Groups * k], Remaining);
    for (Index = Remaining; Index < k; Index++) {
      Buffer[Groups][Index] = fill;
    }
    Buffer[Groups][k] = 0;
  }

  return Buffer;
}

int
main (
  void
  )
{
  char *Str1 = "abcdefghi";
  char *Str2 = "abcdefghij";
  char *Solution1[3] = {"abc", "def", "ghi"};
  char *Solution2[4] = {"abc", "def", "ghi", "jxx"};
  int  RetSize;
  char  **Result;

  //
  // Example 1:
  //
  // Input: s = "abcdefghi", k = 3, fill = "x"
  // Output: ["abc","def","ghi"]
  // Explanation:
  // The first 3 characters "abc" form the first group.
  // The next 3 characters "def" form the second group.
  // The last 3 characters "ghi" form the third group.
  // Since all groups can be completely filled by characters from the string, we do not need to use fill.
  // Thus, the groups formed are "abc", "def", and "ghi".
  // Example 2:
  //
  // Input: s = "abcdefghij", k = 3, fill = "x"
  // Output: ["abc","def","ghi","jxx"]
  // Explanation:
  // Similar to the previous example, we are forming the first three groups "abc", "def", and "ghi".
  // For the last group, we can only use the character 'j' from the string. To complete this group, we add 'x' twice.
  // Thus, the 4 groups formed are "abc", "def", "ghi", and "jxx".
  //
  printf ("\n\n");

  Result = divideString (Str1, 3, 'x', &RetSize);
  if (RetSize == 3 && strcmp (Result[2], "ghi") == 0) {
     printf ("The test result is passed \n");
  } else {
     printf ("The test result is failed \n");
  }

  Result = divideString (Str2, 3, 'x',&RetSize);
  if (RetSize == 4 && strcmp (Result[3], "jxx") == 0) {
    printf ("The test result is passed \n");
  } else {
     printf ("The test result is failed \n");
  }

  return 0;
}
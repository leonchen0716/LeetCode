#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>
#if 0
int Min3 (int a, int b, int c) {
  int Temp;

  Temp = a < b ? a : b;
  return Temp < c ? Temp : c;
}
//
// Given two strings word1 and word2, return the minimum number of operations required to convert word1 to word2.
//
// You have the following three operations permitted on a word:
//
// Insert a character
// Delete a character
// Replace a character
//
// Input: word1 = "intention", word2 = "execution"
// Output: 5
// Explanation:
// intention -> inention (remove 't')
// inention -> enention (replace 'i' with 'e')
// enention -> exention (replace 'n' with 'x')
// exention -> exection (replace 'n' with 'c')
// exection -> execution (insert 'u')
//

//
// In fact, I have no idea about how to resolve this issue and I try to read the article in disucssion
// forum. (Refer to https://leetcode.com/problems/edit-distance/discuss/134133/C-100-DP-O(n2)-space)
// and gread video to explain this solution at https://www.youtube.com/watch?v=We3YDTzNXEk&t=512s
//
// The idea in this table is very clear. Thanks for the share this.
//    e x e c u t i o n
//    0 1 2 3 4 5 6 7 8 9
//  i 1 1 2 3 4 5 6 6 7 8
//  n 2 2 2 3 4 5 6 7 7 7
//  t 3 3 3 3 4 5 5 6 7 8
//  e 4 3 4 3 4 5 6 6 7 8
//  n 5 4 4 4 4 5 6 7 7 7
//  t 6 5 5 5 5 5 5 6 7 8
//  i 7 6 6 6 6 6 6 5 6 7
//  o 8 7 7 7 7 7 7 6 5 6
//  n 9 8 8 8 8 8 8 7 6 5
//
//

int minDistance(char * word1, char * word2){
  int Len1;
  int Len2;
  int **Dp;
  int Index;
  int Row;
  int Col;
  int Result;

  Len1 = strlen (word1);
  Len2 = strlen (word2);

  Dp = (int **)calloc (Len1 + 1, sizeof (int *));
  for (Index = 0; Index < Len1 + 1; Index++) {
    Dp[Index] = (int *)calloc (Len2 + 1, sizeof (int));
  }
  for (Row = 1; Row < Len1 + 1; Row++) {
    Dp[Row][0] = Row;
  }
  for (Col = 1; Col < Len2 + 1; Col++) {
    Dp[0][Col] = Col;
  }

  for (Row = 1; Row < Len1 + 1; Row++) {
    for (Col = 1; Col < Len2 + 1; Col++) {
      if (word1[Row - 1] != word2[Col - 1]) {
        Dp[Row][Col] = 1 + Min3 (Dp[Row - 1][Col - 1], Dp[Row][Col - 1], Dp[Row - 1][Col]);
      } else {
        Dp[Row][Col] = Dp[Row - 1][Col - 1];
      }

    }
  }

  Result = Dp[Len1][Len2];
  for (Index = 0; Index < Len1 + 1; Index++) {
    free (Dp[Index]);
  }
  free (Dp);

  return Result;

//
// Looks like we can use this method in leet code. But can not build successfully in
// real world. The error meesage is "error C2057: expected constant expression"
//
//  int Len1 = strlen (word1);
//  int Len2 = strlen (word2);
//  int Dp[Len1 + 1][Len2 + 1];
}
#endif
#if 1
int Min3 (int a, int b, int c) {
  int Temp;

  Temp = a < b ? a : b;
  return Temp < c ? Temp : c;
}
//
// Given two strings word1 and word2, return the minimum number of operations required to convert word1 to word2.
//
// You have the following three operations permitted on a word:
//
// Insert a character
// Delete a character
// Replace a character
//
// Input: word1 = "intention", word2 = "execution"
// Output: 5
// Explanation:
// intention -> inention (remove 't')
// inention -> enention (replace 'i' with 'e')
// enention -> exention (replace 'n' with 'x')
// exention -> exection (replace 'n' with 'c')
// exection -> execution (insert 'u')
//

//
// In fact, I have no idea about how to resolve this issue and I try to read the article in disucssion
// forum. (Refer to https://leetcode.com/problems/edit-distance/discuss/134133/C-100-DP-O(n2)-space)
// and gread video to explain this solution at https://www.youtube.com/watch?v=We3YDTzNXEk&t=512s
//
// The idea in this table is very clear. Thanks for the share this.
//    e x e c u t i o n
//    0 1 2 3 4 5 6 7 8 9
//  i 1 1 2 3 4 5 6 6 7 8
//  n 2 2 2 3 4 5 6 7 7 7
//  t 3 3 3 3 4 5 5 6 7 8
//  e 4 3 4 3 4 5 6 6 7 8
//  n 5 4 4 4 4 5 6 7 7 7
//  t 6 5 5 5 5 5 5 6 7 8
//  i 7 6 6 6 6 6 6 5 6 7
//  o 8 7 7 7 7 7 7 6 5 6
//  n 9 8 8 8 8 8 8 7 6 5
//
//

int minDistance(char * word1, char * word2){
  int Len1;
  int Len2;
  int **Dp;
  int Index;
  int Row;
  int Col;
  int Insert;
  int Delete;
  int Replace;


  Len1 = strlen (word1);
  Len2 = strlen (word2);

  Dp = (int **)calloc (Len1 + 1, sizeof (int *));
  for (Index = 0; Index < Len1 + 1; Index++) {
    Dp[Index] = (int *)calloc (Len2 + 1, sizeof (int));
  }
  for (Row = 1; Row < Len1 + 1; Row++) {
    Dp[Row][0] = Row;
  }
  for (Col = 1; Col < Len2 + 1; Col++) {
    Dp[0][Col] = Col;
  }

  for (Row = 1; Row < Len1 + 1; Row++) {
    for (Col = 1; Col < Len2 + 1; Col++) {
      if (word1[Row - 1] != word2[Col - 1]) {
        //
        // Use 3 local variables to describe action in DP method to make it easier to read.
        //
        Insert  = 1 + Dp[Row][Col - 1];
        Delete  = 1 + Dp[Row - 1][Col];
        Replace = 1 + Dp[Row - 1][Col - 1];
        Dp[Row][Col] = Min3 (Insert, Delete, Replace);
      } else {
        //
        // Not change, because both of the new added characters are the same
        //
        Dp[Row][Col] = Dp[Row - 1][Col - 1];
      }
    }
  }

  return Dp[Len1][Len2];

//
// Looks like we can use this method in leet code. But can not build successfully in
// real world. The error meesage is "error C2057: expected constant expression"
//
//  int Len1 = strlen (word1);
//  int Len2 = strlen (word2);
//  int Dp[Len1 + 1][Len2 + 1];
}
#endif

void
main (
  void
  )
{
  printf ("The Min distance is %d\n", minDistance ("intention", "execution"));
  printf ("The Min distance is %d\n", minDistance ("horse", "ros"));
}
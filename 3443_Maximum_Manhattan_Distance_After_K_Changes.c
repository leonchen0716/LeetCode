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




typedef struct {
  int Diff;
  int Start;
  int End;
} DIFF;


void
PrintArray2 (DIFF *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
  }
  printf ("\n");
}
//
//
// You are given a string s consisting of the characters 'N', 'S', 'E', and 'W', where s[i] indicates movements in an infinite grid:
//
// 'N' : Move north by 1 unit.
// 'S' : Move south by 1 unit.
// 'E' : Move east by 1 unit.
// 'W' : Move west by 1 unit.
// Initially, you are at the origin (0, 0). You can change at most k characters to any of the four directions.
//
// Find the maximum Manhattan distance from the origin that can be achieved at any time while performing the movements in order.
//
// The Manhattan Distance between two cells (xi, yi) and (xj, yj) is |xi - xj| + |yi - yj|.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// 0 <= k <= s.length
// s consists of only 'N', 'S', 'E', and 'W'.
//
// Runtime  49    ms  Beats  66.67%
// Memory   16.07 MB  Beats  33.33%
//
int maxDistance(char* s, int k) {
  int Record[4] = {0};
  int Index;
  int MaxValue;
  int CurrentMax;
  int MaxUpDown;
  int MinUpDow;
  int MaxLeftRight;
  int MinLeftRight;

  MaxValue = 0;
  MaxUpDown = 0;
  MinUpDow  = 0;
  MaxLeftRight = 0;
  MinLeftRight = 0;
  for (Index = 0; s[Index] != 0; Index++) {
    if (s[Index] == 'N' || s[Index] == 'S') {
      if (s[Index] == 'N') {
        Record[0]++;
      } else {
        Record[1]++;
      }
      if (Record[0] >= Record[1]) {
        MaxUpDown = Record[0];
        MinUpDow  = Record[1];
      } else {
        MaxUpDown = Record[1];
        MinUpDow  = Record[0];
      }
    } else if (s[Index] == 'E' || s[Index] == 'W') {
      if (s[Index] == 'E') {
        Record[2]++;
      } else {
        Record[3]++;
      }
      if (Record[2] >= Record[3]) {
        MaxLeftRight = Record[2];
        MinLeftRight = Record[3];
      } else {
        MaxLeftRight = Record[3];
        MinLeftRight = Record[2];
      }
    }

    if (MinLeftRight + MinUpDow <= k) {
      CurrentMax = MaxUpDown + MaxLeftRight + MinUpDow + MinLeftRight;
    } else {
      CurrentMax = MaxUpDown + MaxLeftRight + k - (MinUpDow + MinLeftRight - k);
    }
    if (MaxValue < CurrentMax) {
      MaxValue = CurrentMax;
    }
  }
  return MaxValue;
}


int
main (
  void
  )
{
  char *str1 = "NWSE";
  char *str2 = "NSWWEW";
  char *str3 = "EWWE";
  char *str4 = "NEEW";
  int  Result;
  //
  //  Example 1:
  //
  //  Input: s = "NWSE", k = 1
  //
  //  Output: 3
  //
  //  Explanation:
  //
  //  Change s[2] from 'S' to 'N'. The string s becomes "NWNE".
  //
  //  Movement	Position (x, y)	Manhattan Distance	Maximum
  //  s[0] == 'N'	(0, 1)	0 + 1 = 1	1
  //  s[1] == 'W'	(-1, 1)	1 + 1 = 2	2
  //  s[2] == 'N'	(-1, 2)	1 + 2 = 3	3
  //  s[3] == 'E'	(0, 2)	0 + 2 = 2	3
  //  The maximum Manhattan distance from the origin that can be achieved is 3. Hence, 3 is the output.
  //
  //  Example 2:
  //
  //  Input: s = "NSWWEW", k = 3
  //
  //  Output: 6
  //
  //  Explanation:
  //
  //  Change s[1] from 'S' to 'N', and s[4] from 'E' to 'W'. The string s becomes "NNWWWW".
  //
  //  The maximum Manhattan distance from the origin that can be achieved is 6. Hence, 6 is the output.
  //
  printf ("\n\n");

  Result = maxDistance (str1, 1);
  if (Result == 3) {
    printf ("The test result is passed and the maxDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDistance () is %d but the result is %d\n",3 , Result);
  }

  Result = maxDistance (str2, 3);
  if (Result == 6) {
    printf ("The test result is passed and the maxDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDistance () is %d but the result is %d\n",6, Result);
  }

  Result = maxDistance (str3, 0);
  if (Result == 1) {
    printf ("The test result is passed and the maxDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDistance () is %d but the result is %d\n",1, Result);
  }

  Result = maxDistance (str4, 1);
  if (Result == 4) {
    printf ("The test result is passed and the maxDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDistance () is %d but the result is %d\n",4, Result);
  }

  return 0;
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Col) {
    HASH_DATA     *Data;
    int           Value;

    Value = Col;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Col) {
  HASH_DATA     *Data;
  int           Value;

  Data = FindValue (Col);
  if (Data == NULL) {
    Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
    Value = Col;
    Data->Id = Value;
    Data->Count = 1;
    HASH_ADD_INT(t, Id, Data);
  } else {
    Data->Count++;
  }

}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

//
// There is a rectangular brick wall in front of you with n rows of bricks.
// The ith row has some number of bricks each of the same height (i.e., one unit)
// but they can be of different widths. The total width of each row is the same.
//
// Draw a vertical line from the top to the bottom and cross the least bricks.
// If your line goes through the edge of a brick, then the brick is not considered
// as crossed. You cannot draw a line just along one of the two vertical edges of
// the wall, in which case the line will obviously cross no bricks.
//
// Given the 2D array wall that contains the information about the wall, return the minimum number
// of crossed bricks after drawing such a vertical line.
//
// Runtime: 40 ms
// Memory Usage: 14.2 MB
//
int leastBricks(int** wall, int wallSize, int* wallColSize){
  int  Row;
  int  Col;
  int  CurrentCol;
  int  MaxNoBricks;
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  t = NULL;
  for (Row = 0; Row < wallSize; Row++) {
    CurrentCol = 0;
    for (Col = 0; Col < wallColSize[Row] - 1; Col++) {
      CurrentCol += wall[Row][Col];
      AddValue (CurrentCol);
    }
  }
  MaxNoBricks = 0;
  HASH_ITER(hh, t, Data, Temp) {
    if (Data->Count > MaxNoBricks) {
      MaxNoBricks = Data->Count;
    }
  }
  FreeHash ();
  return wallSize - MaxNoBricks;
}

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

//
// Example 1:
//
// Input: wall = [[1,2,2,1],[3,1,2],[1,3,2],[2,4],[3,1,2],[1,3,1,1]]
// Output: 2
// Example 2:
//
// Input: wall = [[1],[1],[1]]
// Output: 3
void
main (
  void
  )
{
  int  Data10[4] = {1,2,2,1};
  int  Data11[3] = {3,1,2};
  int  Data12[3] = {1,3,2};
  int  Data13[2] = {2,4};
  int  Data14[3] = {3,1,2};
  int  Data15[4] = {1,3,1,1};
  int  **Data1;
  int  Row;
  int  Col;
  int  *Cols;


  Cols = malloc (6 * sizeof (int));
  Data1 = malloc (6 * sizeof (int*));
  Data1[0] = malloc (4 * sizeof (int));
  memcpy (Data1[0], Data10, 4 * sizeof (int));
  Cols[0] = 4;
  Data1[1] = malloc (3 * sizeof (int));
  memcpy (Data1[1], Data11, 3 * sizeof (int));
  Cols[1] = 3;
  Data1[2] = malloc (3 * sizeof (int));
  memcpy (Data1[2], Data12, 3 * sizeof (int));
  Cols[2] = 3;
  Data1[3] = malloc (2 * sizeof (int));
  memcpy (Data1[3], Data13, 2 * sizeof (int));
  Cols[3] = 2;
  Data1[4] = malloc (3 * sizeof (int));
  memcpy (Data1[4], Data14, 3 * sizeof (int));
  Cols[4] = 3;
  Data1[5] = malloc (4 * sizeof (int));
  memcpy (Data1[5], Data15, 4 * sizeof (int));
  Cols[5] = 4;
  PrintDoulbePointer (Data1, 6, Cols);

  printf ("leastBricks is %d\n", leastBricks (Data1, 6, Cols));

}




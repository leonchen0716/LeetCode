#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;

void
PrintMatrix (int **matrix, int matrixSize) {

  int Col;
  int Row;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");
}

void Dfs (int** isConnected, int *Visited, int Row, int Cols) {
  int  Col;

  for (Col = 0; Col < Cols; Col++) {
    if (isConnected[Row][Col] == 1 && Visited[Col] == 0) {
      Visited[Col] = 1;
      Dfs (isConnected, Visited, Col, Cols);
    }
  }

}

//
// There are n cities. Some of them are connected, while some are not. If city a is
// connected directly with city b, and city b is connected directly with city c,
// then city a is connected indirectly with city c.
//
// A province is a group of directly or indirectly connected cities and no other cities
// outside of the group.
//
// You are given an n x n matrix isConnected where isConnected[i][j] = 1 if the ith city
// and the jth city are directly connected, and isConnected[i][j] = 0 otherwise.
//
// Return the total number of provinces.
//
// Runtime: 48 ms
// Memory Usage: 7.3 MB
//
int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize){

  int   *Visited;
  int   Row;
  int   Count;

  Visited = calloc (isConnectedSize, sizeof (int));
  Count = 0;

  for (Row = 0; Row < isConnectedSize; Row++) {
    if (Visited[Row] == 0) {
      Dfs (isConnected, Visited, Row, isConnectedSize);
      Count++;
    }
  }
  free (Visited);
  return Count;
}
//
// Example 1:
//
//
// Input: isConnected = [[1,1,0],[1,1,0],[0,0,1]]
// Output: 2
// Example 2:
//
//
// Input: isConnected = [[1,0,0],[0,1,0],[0,0,1]]
// Output: 3
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1,1,0}, {1,1,0}, {0,0,1}};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{1,0,0},{0,1,0},{0,0,1}};
  int **Matrix2;
  int Index;
  int ColSize[3] = {3, 3, 3};

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  printf ("findCircleNum is %d\n", findCircleNum (Matrix1, 3, ColSize));

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }

  printf ("findCircleNum is %d\n", findCircleNum (Matrix2, 3, ColSize));
}
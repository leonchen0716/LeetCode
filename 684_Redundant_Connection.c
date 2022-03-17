#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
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
int Find (int  *Record, int Value) {

//  return Record[Value] == 0 ? Value : Find (Record, Record[Value]);
  while (Record[Value] != 0) {
    Value = Record[Value];
  }
  return Value;

}

//
// In this problem, a tree is an undirected graph that is connected and has no cycles.
//
// You are given a graph that started as a tree with n nodes labeled from 1 to n, with
// one additional edge added. The added edge has two different vertices chosen from 1 to n,
// and was not an edge that already existed. The graph is represented as an array edges of
// length n where edges[i] = [ai, bi] indicates that there is an edge between nodes ai and
// bi in the graph.
//
// Return an edge that can be removed so that the resulting graph is a tree of n nodes.
// If there are multiple answers, return the answer that occurs last in the input.
//
// Recursion version:
// Runtime: 20 ms
// Memory Usage: 6.2 MB
//
// Loop version:
// Runtime: 10 ms
// Memory Usage: 6 MB
//
int* findRedundantConnection(int** edges, int edgesSize, int* edgesColSize, int* returnSize){
  int  *Record;
  int  Index;
  int  U;
  int  V;

  *returnSize = 2;
  Record = calloc (edgesSize + 1, sizeof (int));
  for (Index = 0; Index < edgesSize; Index++) {
    U = Find (Record, edges[Index][0]);
    V = Find (Record, edges[Index][1]);
    if (U == V) {
      free (Record);
      return edges[Index];
    }
    Record[U] = V;
  }
  free (Record);
  return edges[0];

}
//
// Example 1:
//
//
// Input: edges = [[1,2],[1,3],[2,3]]
// Output: [2,3]
// Example 2:
//
//
// Input: edges = [[1,2],[2,3],[3,4],[1,4],[1,5]]
// Output: [1,4]
//
void
main (
  void
  )
{
  int Matrix1Temp[3][2] = {{1,2}, {1,3}, {2,3}};
  int **Matrix1;
  int Matrix2Temp[5][2] = {{1,2}, {2,3}, {3,4}, {1,4}, {1,5}};
  int **Matrix2;
  int Index;
  int ColSize;
  int RetSize;
  int *RetBuffer;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  RetBuffer = findRedundantConnection (Matrix1, 3, &ColSize, &RetSize);

  PrintArray (RetBuffer, RetSize);

  Matrix2 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  RetBuffer = findRedundantConnection (Matrix2, 5, &ColSize, &RetSize);
  PrintArray (RetBuffer, RetSize);
}



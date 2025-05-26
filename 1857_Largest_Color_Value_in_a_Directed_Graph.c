#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#include "uthash.h"


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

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
// There is a directed graph of n colored nodes and m edges. The nodes are numbered from 0 to n - 1.
//
// You are given a string colors where colors[i] is a lowercase English letter representing the color
// of the ith node in this graph (0-indexed). You are also given a 2D array edges where edges[j] = [aj, bj]
// indicates that there is a directed edge from node aj to node bj.
//
// A valid path in the graph is a sequence of nodes x1 -> x2 -> x3 -> ... -> xk such that there is a
// directed edge from xi to xi+1 for every 1 <= i < k. The color value of the path is the number of nodes
// that are colored the most frequently occurring color along that path.
//
// Return the largest color value of any valid path in the given graph, or -1 if the graph contains a cycle.
//
// Constraints:
//
// n == colors.length
// m == edges.length
// 1 <= n <= 10^5
// 0 <= m <= 10^5
// colors consists of lowercase English letters.
// 0 <= aj, bj < n
//
// Runtime  356   ms  Beats  25.00%
// Memory   95.16 MB  Beats  25.00%
//
int largestPathValue(char * colors, int** edges, int edgesSize, int* edgesColSize){
  int   *InDegree;
  int   *Queue;
  int   *Items;
  int   Len;
  int   Index;
  int   Front;
  int   Rare;
  int   **Record;
  int   Start;
  int   **Cnt;
  int   Result;
  int   ParsingTimes;
  int   Row;
  int   C;

  //
  // Using topological sort to resolve this problem.
  //

  //
  // Store InDegree.
  //
  Len = strlen (colors);
  InDegree = calloc (Len, sizeof(int));
  Items    = calloc (Len, sizeof(int));
  Queue    = calloc (Len, sizeof(int));
  for (Index = 0; Index < edgesSize; Index++) {
    InDegree[edges[Index][1]]++;
  }

  //
  // Initialize Queue by puting InDegree is 0 member.
  //
  Front = 0;
  Rare  = 0;
  for (Index = 0; Index < Len; Index++) {
    if (InDegree[Index] == 0) {
      Queue[Rare++] = Index;
    }
  }
  //
  // Initialize Record.
  // 1. Calculate items every row first.
  // 2. Put the record according to edges
  //
  for (Index = 0; Index < edgesSize; Index++) {
    Items[edges[Index][0]]++;
  }
  Record = malloc (Len * sizeof(int *));
  for (Index = 0; Index < Len; Index++) {
    Record[Index] = malloc (Items[Index] * sizeof(int));
  }
  memset (Items, 0, Len * sizeof(int));
  for (Index = 0; Index < edgesSize; Index++) {
    Start = edges[Index][0];
    Record[Start][Items[Start]++] = edges[Index][1];
  }
  //
  // Initialize 2D array to store character counts.
  //
  Cnt = malloc (Len * sizeof(int *));
  for (Index = 0; Index < Len; Index++) {
    Cnt[Index] = calloc (26, sizeof(int));
  }

  //
  // Using topological sort to get path.
  // Need calculate max count of color while doing this sort.
  //
  Result        = 0;
  ParsingTimes  = 0;
  while (Front < Rare) {
    ParsingTimes++;
    Index = Queue[Front++];
    ++Cnt[Index][colors[Index] - 'a'];
    Result = MAX (Result, Cnt[Index][colors[Index] - 'a']);

    for (Row = 0; Row < Items[Index]; Row++) {
      for (C = 0; C < 26; C++) {
        Start = Record[Index][Row];
        Cnt[Start][C] = MAX (Cnt[Start][C], Cnt[Index][C]);
      }
      InDegree[Record[Index][Row]]--;
      if (InDegree[Record[Index][Row]] == 0) {
        Queue[Rare++] = Record[Index][Row];
      }
    }
  }

  return ParsingTimes != Len ? -1 : Result;
}

void
main (
  void
  )
{
  int  edges1[4][2] = {{0,1},{0,2},{2,3},{3,4}};
  int  edges2[1][2] = {{0,0}};
  int  **edges;
  char  *colors1 = "abaca";
  char  *colors2 = "a";
  int   Result;
  int   Column;
  int   Row;
  //
  //Example 1:
  //
  //
  //
  //Input: colors = "abaca", edges = [[0,1],[0,2],[2,3],[3,4]]
  //Output: 3
  //Explanation: The path 0 -> 2 -> 3 -> 4 contains 3 nodes that are colored "a" (red in the above image).
  //Example 2:
  //
  //
  //
  //Input: colors = "a", edges = [[0,0]]
  //Output: -1
  //Explanation: There is a cycle from 0 to 0.
  //

  edges = malloc (4 * sizeof(int *));
  for (Row = 0; Row < 4; Row++) {
    edges[Row] = malloc (2 * sizeof(int));
    memcpy (edges[Row], edges1[Row], 2 * sizeof(int));
  }

  Column = 2;
  Result = largestPathValue (colors1, edges, 4, &Column);
  if (Result == 3) {
    printf ("The largestPathValue () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected largestPathValue () is %d but it is %d. The test result is failed\n", 3, Result);
  }

  edges = malloc (1 * sizeof(int *));
  for (Row = 0; Row < 1; Row++) {
    edges[Row] = malloc (2 * sizeof(int));
    memcpy (edges[Row], edges2[Row], 2 * sizeof(int));
  }

  Column = 2;
  Result = largestPathValue (colors2, edges, 1, &Column);
  if (Result == -1) {
    printf ("The largestPathValue () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected largestPathValue () is %d but it is %d. The test result is failed\n", -1, Result);
  }
}
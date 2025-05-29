#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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


PrintDoulbePointer (int ** matrix, int matrixSize) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; matrix[Row][Col] != -1; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}
#if 0
typedef struct {
  int   Parent;
  int   Node;
} QUEUE;

int * Build (int **Edges, int EdgesSize, int k) {
  int    *Items;
  int    *Temp;
  int    Index;
  int    **Graph;
  int    Offset;
  QUEUE    *Queue;
  int    Front;
  int    Front2;
  int    Rare;
  int    Parent;
  int    TryTimes;
  int    *Result;
  int    G;
  int    Cnt;

  if (k < 0) {
    return calloc (EdgesSize + 1, sizeof(int));
  }

  Items = calloc (EdgesSize + 1, sizeof(int));
  Temp = calloc (EdgesSize + 1, sizeof(int));
  for (Index = 0; Index < EdgesSize; Index++) {
    Items[Edges[Index][0]]++;
    Items[Edges[Index][1]]++;
  }

  Graph = malloc ((EdgesSize + 1) * sizeof(int *));
  for (Index = 0; Index < EdgesSize + 1; Index++) {
    Graph[Index] = malloc ((Items[Index] + 1) * sizeof(int));
    Graph[Index][Items[Index]] = -1;
  }

  for (Index = 0; Index < EdgesSize; Index++) {
    Graph[Edges[Index][0]][Temp[Edges[Index][0]]++] = Edges[Index][1];
    Graph[Edges[Index][1]][Temp[Edges[Index][1]]++] = Edges[Index][0];
  }
  free (Items);
  free (Temp);

  Queue  = malloc ((2 * EdgesSize + 1) * sizeof (QUEUE));
  Result = malloc ((EdgesSize + 1) * sizeof (int));

  for (Index = 0; Index < EdgesSize + 1; Index++) {
    Front    = 0;
    Rare     = 0;
    TryTimes = 0;
    Cnt      = 1;
    Parent   = 2000;

    Queue[Rare].Node = Index;
    Queue[Rare].Parent = -1;
    Rare++;
    while (TryTimes < k) {
      TryTimes++;
      Front2 = Rare;
      while (Front < Front2) {
        for (G = 0; Graph[Queue[Front].Node][G] != -1; G++) {
          if (Parent == Graph[Queue[Front].Node][G]) {
            continue;
          }

          Queue[Rare].Node   = Graph[Queue[Front].Node][G];
          Queue[Rare].Parent = Queue[Front].Node;
          Rare++;
          Cnt++;
        }
        Front++;
        Parent = Queue[Front].Parent;
      }
      Front2 = Rare;
    }

    Result[Index] = Cnt;
  }

  for (Index = 0; Index < EdgesSize + 1; Index++) {
    free (Graph[Index]);
  }
  free (Graph);
  free(Queue);
  return Result;
}



//
// There exist two undirected trees with n and m nodes, with distinct labels in ranges [0, n - 1] and [0, m - 1], respectively.
//
// You are given two 2D integer arrays edges1 and edges2 of lengths n - 1 and m - 1, respectively, where edges1[i] = [ai, bi]
// indicates that there is an edge between nodes ai and bi in the first tree and edges2[i] = [ui, vi] indicates that there is
// an edge between nodes ui and vi in the second tree. You are also given an integer k.
//
// Node u is target to node v if the number of edges on the path from u to v is less than or equal to k. Note that a node is
//   always target to itself.
//
// Return an array of n integers answer, where answer[i] is the maximum possible number of nodes target to node i of the first
// tree if you have to connect one node from the first tree to another node in the second tree.
//
// Note that queries are independent from each other. That is, for every query you will remove the added edge before proceeding
// to the next query.
//
//
// Constraints:
//
// 2 <= n, m <= 1000
// edges1.length == n - 1
// edges2.length == m - 1
// edges1[i].length == edges2[i].length == 2
// edges1[i] = [ai, bi]
// 0 <= ai, bi < n
// edges2[i] = [ui, vi]
// 0 <= ui, vi < m
// The input is generated such that edges1 and edges2 represent valid trees.
// 0 <= k <= 1000
//
//
// Runtime  195   ms  Beats  0.00%
// Memory   19.60 MB  Beats  -%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* maxTargetNodes(int** edges1, int edges1Size, int* edges1ColSize, int** edges2, int edges2Size, int* edges2ColSize, int k, int* returnSize) {
    int   *Result1;
    int   *Result2;
    int   Index;
    int   Max;

  //
  // Most of solution uses DFS to do this. But I use BFS to this and performance is very bad.
  // need spend some time to study DFS method.
  //

  //
  // Calculate the max value in tree 2 first.
  //
  Result2 = Build (edges2, edges2Size, k -1);
  Result1 = Build (edges1, edges1Size, k);
  Max = 0;
  for (Index = 0; Index < edges2Size + 1; Index++) {
    if (Max < Result2[Index]) {
      Max = Result2[Index];
    }
  }
  for (Index = 0; Index < edges1Size + 1; Index++) {
    Result1[Index] += Max;
  }
  free (Result2);
  *returnSize = edges1Size + 1;
  return Result1;
}
#endif

int Dfs (int Node, int Parent, int k, int **Graph) {
  int   Index;
  int   Result;

  if (k < 0) {
    return 0;
  }
  Result = 1;
  for (Index = 0; Graph[Node][Index] != -1; Index++) {
    if (Parent == Graph[Node][Index]) {
      continue;
    }
    Result += Dfs (Graph[Node][Index], Node, k - 1, Graph);
  }
  return Result;
}

int * Build (int **Edges, int EdgesSize, int k) {
  int    *Items;
  int    *Temp;
  int    Index;
  int    **Graph;
  int    *Result;

  if (k < 0) {
    return calloc (EdgesSize + 1, sizeof(int));
  }

  Items = calloc (EdgesSize + 1, sizeof(int));
  Temp = calloc (EdgesSize + 1, sizeof(int));
  for (Index = 0; Index < EdgesSize; Index++) {
    Items[Edges[Index][0]]++;
    Items[Edges[Index][1]]++;
  }

  Graph = malloc ((EdgesSize + 1) * sizeof(int *));
  for (Index = 0; Index < EdgesSize + 1; Index++) {
    Graph[Index] = malloc ((Items[Index] + 1) * sizeof(int));
    Graph[Index][Items[Index]] = -1;
  }

  for (Index = 0; Index < EdgesSize; Index++) {
    Graph[Edges[Index][0]][Temp[Edges[Index][0]]++] = Edges[Index][1];
    Graph[Edges[Index][1]][Temp[Edges[Index][1]]++] = Edges[Index][0];
  }
  free (Items);
  free (Temp);


  Result = malloc ((EdgesSize + 1) * sizeof (int));
  for (Index = 0; Index < EdgesSize + 1; Index++) {
    Result[Index] = Dfs (Index, -1, k, Graph);
  }
  free (Graph);
  return Result;
}



//
// There exist two undirected trees with n and m nodes, with distinct labels in ranges [0, n - 1] and [0, m - 1], respectively.
//
// You are given two 2D integer arrays edges1 and edges2 of lengths n - 1 and m - 1, respectively, where edges1[i] = [ai, bi]
// indicates that there is an edge between nodes ai and bi in the first tree and edges2[i] = [ui, vi] indicates that there is
// an edge between nodes ui and vi in the second tree. You are also given an integer k.
//
// Node u is target to node v if the number of edges on the path from u to v is less than or equal to k. Note that a node is
//   always target to itself.
//
// Return an array of n integers answer, where answer[i] is the maximum possible number of nodes target to node i of the first
// tree if you have to connect one node from the first tree to another node in the second tree.
//
// Note that queries are independent from each other. That is, for every query you will remove the added edge before proceeding
// to the next query.
//
//
// Constraints:
//
// 2 <= n, m <= 1000
// edges1.length == n - 1
// edges2.length == m - 1
// edges1[i].length == edges2[i].length == 2
// edges1[i] = [ai, bi]
// 0 <= ai, bi < n
// edges2[i] = [ui, vi]
// 0 <= ui, vi < m
// The input is generated such that edges1 and edges2 represent valid trees.
// 0 <= k <= 1000
//
//
// Runtime 111   ms  Beats  100.00%
// Memory  18.42 MB  Beats  100.00%
//
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* maxTargetNodes(int** edges1, int edges1Size, int* edges1ColSize, int** edges2, int edges2Size, int* edges2ColSize, int k, int* returnSize) {
    int   *Result1;
    int   *Result2;
    int   Index;
    int   Max;

  //
  // Using DFS to implement solution for this problem.
  //

  //
  // Calculate the max value in tree 2 first.
  //
  Result2 = Build (edges2, edges2Size, k -1);
  Result1 = Build (edges1, edges1Size, k);
  Max = 0;
  for (Index = 0; Index < edges2Size + 1; Index++) {
    if (Max < Result2[Index]) {
      Max = Result2[Index];
    }
  }
  for (Index = 0; Index < edges1Size + 1; Index++) {
    Result1[Index] += Max;
  }
  free (Result2);
  *returnSize = edges1Size + 1;
  return Result1;
}



int
main (
  void
  )
{
  int  Result;
  int  **edges1;
  int  **edges2;
  int  edges11[4][2] = {{0,1},{0,2},{2,3},{2,4}};
  int  edges12[7][2] = {{0,1},{0,2},{0,3},{2,7},{1,4},{4,5},{4,6}};
  int  edges21[4][2] = {{0,1},{0,2},{0,3},{0,4}};
  int  edges22[3][2] = {{0,1},{1,2},{2,3}};
  int  Result1[5] = {9,7,9,8,8};
  int  Result2[5] = {6,3,3,3,3};
  int  Col1;
  int  Col2;
  int  ReturnSize;
  int  *Buffer;
  int  Index;
  //
  // Example 1:
  //
  // Input: edges1 = [[0,1],[0,2],[2,3],[2,4]], edges2 = [[0,1],[0,2],[0,3],[2,7],[1,4],[4,5],[4,6]], k = 2
  //
  // Output: [9,7,9,8,8]
  //
  // Explanation:
  //
  // For i = 0, connect node 0 from the first tree to node 0 from the second tree.
  // For i = 1, connect node 1 from the first tree to node 0 from the second tree.
  // For i = 2, connect node 2 from the first tree to node 4 from the second tree.
  // For i = 3, connect node 3 from the first tree to node 4 from the second tree.
  // For i = 4, connect node 4 from the first tree to node 4 from the second tree.
  //
  // Example 2:
  //
  // Input: edges1 = [[0,1],[0,2],[0,3],[0,4]], edges2 = [[0,1],[1,2],[2,3]], k = 1
  //
  // Output: [6,3,3,3,3]
  //
  // Explanation:
  //
  // For every i, connect node i of the first tree with any node of the second tree.
  //


  printf ("\n\n");

  edges1 = malloc (4 * sizeof(int *));
  for (Index = 0; Index < 4; Index++) {
    edges1[Index] = malloc (2 * sizeof(int));
    memcpy (edges1[Index], edges11[Index], sizeof(int) * 2);
  }

  edges2 = malloc (7 * sizeof(int *));
  for (Index = 0; Index < 7; Index++) {
    edges2[Index] = malloc (2 * sizeof(int));
    memcpy (edges2[Index], edges12[Index], sizeof(int) * 2);
  }

  Col1 = 2;
  Col2 = 2;
  Buffer = maxTargetNodes (edges1, 4, &Col1, edges2, 7, &Col2, 2, &ReturnSize);
  if (ReturnSize == sizeof(Result1) / sizeof(int) && memcmp (Buffer, Result1, sizeof(Result1)) == 0) {
    printf ("The test result is passed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
  } else {
    printf ("The test result is failed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
    printf ("But the expected result is.....\n");
    PrintArray (Result1, sizeof(Result1) / sizeof(int));
  }

  printf ("\n\n");

  edges1 = malloc (4 * sizeof(int *));
  for (Index = 0; Index < 4; Index++) {
    edges1[Index] = malloc (2 * sizeof(int));
    memcpy (edges1[Index], edges21[Index], sizeof(int) * 2);
  }

  edges2 = malloc (3 * sizeof(int *));
  for (Index = 0; Index < 3; Index++) {
    edges2[Index] = malloc (2 * sizeof(int));
    memcpy (edges2[Index], edges22[Index], sizeof(int) * 2);
  }

  Col1 = 2;
  Col2 = 2;
  Buffer = maxTargetNodes (edges1, 4, &Col1, edges2, 3, &Col2, 1, &ReturnSize);
  if (ReturnSize == sizeof(Result2) / sizeof(int) && memcmp (Buffer, Result2, sizeof(Result2)) == 0) {
    printf ("The test result is passed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
  } else {
    printf ("The test result is failed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
    printf ("But the expected result is.....\n");
    PrintArray (Result2, sizeof(Result2) / sizeof(int));
  }

  return 0;
}
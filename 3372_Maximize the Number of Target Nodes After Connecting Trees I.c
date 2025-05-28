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

int ** Build (int **Edges, int EdgesSize) {
  int   *Cnt;
  int   *Temp;
  int   Index;
  int   **Graph;
  int   Offset;

  Cnt = calloc (EdgesSize + 1, sizeof(int));
  Temp = calloc (EdgesSize + 1, sizeof(int));
  for (Index = 0; Index < EdgesSize; Index++) {
    Cnt[Edges[Index][0]]++;
    Cnt[Edges[Index][1]]++;
  }

  Graph = malloc ((EdgesSize + 1) * sizeof(int *));
  for (Index = 0; Index < EdgesSize + 1; Index++) {
    Graph[Index] = malloc ((Cnt[Index] + 1) * sizeof(int));
    Graph[Index][Cnt[Index]] = -1;
  }

  for (Index = 0; Index < EdgesSize; Index++) {
    Offset = Temp[Edges[Index][0]];
    Graph[Edges[Index][0]][Offset] = Edges[Index][1];
    Temp[Edges[Index][0]]++;

    Offset = Temp[Edges[Index][1]];
    Graph[Edges[Index][1]][Offset] = Edges[Index][0];
    Temp[Edges[Index][1]]++;
  }
  free (Cnt);
  free (Temp);
  return Graph;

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
// Runtime  235   ms  Beats  0.00%
// Memory   19.26 MB  Beats  -%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* maxTargetNodes(int** edges1, int edges1Size, int* edges1ColSize, int** edges2, int edges2Size, int* edges2ColSize, int k, int* returnSize) {
  int   *Record;
  int   *Queue;
  int   *Result;
  int   Max;
  int   Cnt;
  int   TryTimes;
  int   **Graph;
  int   Front;
  int   Front2;
  int   Rare;
  int   Index;
  int   G;

  //
  // Most of solution uses DFS to do this. But I use BFS to this and performance is very bad.
  // need spend some time to study DFS method.
  //

  //
  // Calculate the max value in tree 2 first.
  //
  Graph = Build (edges2, edges2Size);
  Queue = malloc ((edges2Size + 1) * sizeof (int));
  Record = malloc ((edges2Size + 1) * sizeof (int));

  Max = 0;
  if (k - 1 == 0) {
    Max = 1;
  }
  if (k - 1 > 0) {
    for (Index = 0; Index < edges2Size + 1; Index++) {
      Front    = 0;
      Rare     = 0;
      TryTimes = 1;
      Cnt      = 1;
      memset (Record, 0, (edges2Size + 1) * sizeof (int));
      Record[Index] = 1;
      for (G = 0; Graph[Index][G] != -1; G++) {
        if (Record[Graph[Index][G]] != 0) {
          continue;
        }
        Record[Graph[Index][G]] = 1;
        Queue[Rare++] = Graph[Index][G];
        Cnt++;
      }
      Front2 = Rare;
      while (TryTimes < k - 1) {
        TryTimes++;
        while (Front < Front2) {
          for (G = 0; Graph[Queue[Front]][G] != -1; G++) {
            if (Record[Graph[Queue[Front]][G]] != 0) {
               continue;
            }
            Record[Graph[Queue[Front]][G]] = 1;
            Queue[Rare++] = Graph[Queue[Front]][G];
            Cnt++;
          }
          Front++;
        }
        Front2 = Rare;
      }
      if(Max < Cnt) {
        Max = Cnt;
      }
    }
  }
  free (Queue);
  free (Record);
  for (Index = 0; Index < edges2Size + 1; Index++) {
    free (Graph[Index]);
  }
  free (Graph);

  //
  // Calculate the data in tree 1  and add max value from tree 2.
  //
  Graph = Build (edges1, edges1Size);
  Queue = malloc ((edges1Size + 1) * sizeof (int));
  Record = malloc ((edges1Size + 1) * sizeof (int));
  Result = malloc ((edges1Size + 1) * sizeof (int));
  if (k > 0) {
    for (Index = 0; Index < edges1Size + 1; Index++) {
      Front    = 0;
      Rare     = 0;
      TryTimes = 1;
      Cnt      = 1;
      memset (Record, 0, (edges1Size + 1) * sizeof (int));
      Record[Index] = 1;
      for (G = 0; Graph[Index][G] != -1; G++) {
        if (Record[Graph[Index][G]] != 0) {
          continue;
        }
        Record[Graph[Index][G]] = 1;
        Queue[Rare++] = Graph[Index][G];
        Cnt++;
      }
      Front2 = Rare;
      while (TryTimes < k) {
        TryTimes++;
        while (Front < Front2) {
          for (G = 0; Graph[Queue[Front]][G] != -1; G++) {
            if (Record[Graph[Queue[Front]][G]] != 0) {
               continue;
            }
            Record[Graph[Queue[Front]][G]] = 1;
            Queue[Rare++] = Graph[Queue[Front]][G];
            Cnt++;
          }
          Front++;
        }
        Front2 = Rare;
      }
      Result[Index] = Cnt + Max;
    }
  } else {
    for (Index = 0; Index < edges1Size + 1; Index++) {
      Result[Index] = 1;
    }
  }

  free (Queue);
  free (Record);
  for (Index = 0; Index < edges1Size + 1; Index++) {
    free (Graph[Index]);
  }
  free (Graph);
  *returnSize = edges1Size + 1;
  return Result;
}

#if 0
//
// Copy the DFS solution for leetcode and need study it later.
//
int dfs(int node, int parent, int** children, int* childrenColSize, int k) {
    if (k < 0) {
        return 0;
    }
    int res = 1;
    for (int i = 0; i < childrenColSize[node]; i++) {
        int child = children[node][i];
        //
        // Skip Child == Parent case to make sure the graph will not come back to parent node.
        // if so, we can make sure all of the nodes are unique.
        //
        if (child == parent) {
            continue;
        }
        res += dfs(child, node, children, childrenColSize, k - 1);
    }
    return res;
}

int* build(int** edges, int edgesSize, int k) {
    int n = edgesSize + 1;
    int** children = (int**)malloc(n * sizeof(int*));
    int* childrenColSize = (int*)malloc(n * sizeof(int));
    memset(childrenColSize, 0, n * sizeof(int));
    for (int i = 0; i < edgesSize; i++) {
        childrenColSize[edges[i][0]]++;
        childrenColSize[edges[i][1]]++;
    }
    for (int i = 0; i < n; i++) {
        children[i] = (int*)malloc(childrenColSize[i] * sizeof(int));
        childrenColSize[i] = 0;
    }
    for (int i = 0; i < edgesSize; i++) {
        children[edges[i][0]][childrenColSize[edges[i][0]]++] = edges[i][1];
        children[edges[i][1]][childrenColSize[edges[i][1]]++] = edges[i][0];
    }
    int* res = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        res[i] = dfs(i, -1, children, childrenColSize, k);
    }
    for (int i = 0; i < n; i++) {
        free(children[i]);
    }
    free(children);
    free(childrenColSize);
    return res;
}

int* maxTargetNodes(int** edges1, int edges1Size, int* edges1ColSize,
                    int** edges2, int edges2Size, int* edges2ColSize, int k,
                    int* returnSize) {
    int n = edges1Size + 1;
    int* count1 = build(edges1, edges1Size, k);
    int* count2 = build(edges2, edges2Size, k - 1);
    int maxCount = 0;
    for (int i = 0; i < edges2Size + 1; i++) {
        if (count2[i] > maxCount) {
            maxCount = count2[i];
        }
    }
    int* res = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        res[i] = count1[i] + maxCount;
    }
    *returnSize = n;
    free(count1);
    free(count2);
    return res;
}
#endif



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
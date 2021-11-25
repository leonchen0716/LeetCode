#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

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

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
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
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


//
//
// A tree is an undirected graph in which any two vertices are connected by exactly one path.
// In other words, any connected graph without simple cycles is a tree.
//
// Given a tree of n nodes labelled from 0 to n - 1, and an array of n - 1 edges where edges[i] = [ai, bi]
// indicates that there is an undirected edge between the two nodes ai and bi in the tree, you can choose any
// node of the tree as the root. When you select a node x as the root, the result tree has height h. Among all
// possible rooted trees, those with minimum height (i.e. min(h))  are called minimum height trees (MHTs).
//
// Return a list of all MHTs' root labels. You can return the answer in any order.
//
// The height of a rooted tree is the number of edges on the longest downward path between the root
// and a leaf.
//
// Input: n = 4, edges = [[1,0],[1,2],[1,3]]
// Output: [1]
// Explanation: As shown, the height of the tree is 1 when the root is the node with label 1 which is the only MHT.
//
// Input: n = 6, edges = [[3,0],[3,1],[3,2],[3,4],[5,4]]
// Output: [3,4]
//
// Input: n = 1, edges = []
// Output: [0]
//
// Input: n = 2, edges = [[0,1]]
// Output: [0,1]
// Runtime: 55 ms
// Memory Usage: 14.1 MB
//
int* findMinHeightTrees(int n, int** edges, int edgesSize, int* edgesColSize, int* returnSize){
  int  *ReturnBuffer;
  int  **Graph;
  int  *GraphCol;
  int  *ColBaseSize;
  int  Index;
  int  Index1;
  int  Begin;
  int  End;
  int  *Next;
  int  NextCount;
  int  *TmpPtr;
  int  *Degree;
  int  Count;


  //
  // Refer to the solution from https://www.youtube.com/watch?v=pUtxTz134qM
  // The idea is the minimum height tree must be from highest degree node.
  // The most degree need minimum height to includes all nodes.
  // If so, we can try to remove all of the degree 1 nodes. Once remove 1
  // node, update the degree for the node which is adjacent with the remove
  // nodes. Once the remaining nodes is smaller than 2, they are the nodes has
  // minimum height tree.
  //
  ReturnBuffer = (int *)malloc (n * sizeof (int));
  if (n == 1) {
    ReturnBuffer[0] = 0;
    *returnSize = 1;
    return ReturnBuffer;
  }


  GraphCol       = (int *)malloc (n * sizeof (int));
  ColBaseSize    = (int *)malloc (n * sizeof (int));
  Graph          = (int **)malloc (n * sizeof (int *));
  for (Index = 0; Index < n; Index++) {
    GraphCol[Index]    = 0;
    ColBaseSize[Index] = 5;
    Graph[Index] = (int *)malloc (ColBaseSize[Index] * sizeof (int));
  }

  //
  // Build Grpah Adjacency List by array.
  //
  for (Index = 0; Index < edgesSize; Index++) {
    Begin = edges[Index][0];
    End   = edges[Index][1];

    if (GraphCol[Begin] == ColBaseSize[Begin]) {
      ColBaseSize[Begin] *= 2;
      Graph[Begin] = realloc (Graph[Begin], ColBaseSize[Begin] * sizeof (int));
    }
    if (GraphCol[End] == ColBaseSize[End]) {
      ColBaseSize[End] *= 2;
      Graph[End] = realloc (Graph[End], ColBaseSize[End] * sizeof (int));
    }
    Graph[Begin][GraphCol[Begin]++] = End;
    Graph[End][GraphCol[End]++] = Begin;
  }

  Degree = (int *)malloc (n * sizeof (int));
  *returnSize = 0;
  for (Index = 0; Index < n; Index++) {
    Degree[Index] = GraphCol[Index];
    if (GraphCol[Index] == 1) {
      ReturnBuffer[(*returnSize)++] = Index;
    }
  }

  Count = n;
  Next = (int *)malloc (n * sizeof (int));
  while (Count > 2) {
    NextCount = 0;
    for (Index = 0; Index < *returnSize; Index ++) {
      End = ReturnBuffer[Index];
      Count--;
      for (Index1 = 0; Index1 < GraphCol[End]; Index1++) {
        Begin = Graph[End][Index1];
        Degree[Begin]--;
        if (Degree[Begin] == 1) {
          Next[NextCount++] = Graph[End][Index1];
        }
      }
    }
    *returnSize = NextCount;
    TmpPtr = ReturnBuffer;
    ReturnBuffer = Next;
    Next = TmpPtr;
  }

  for (Index = 0; Index < n; Index++) {
    free (Graph[Index]);
  }
  free (Graph);
  free (GraphCol);
  free (ColBaseSize);
  free (Next);
  free (Degree);

  return ReturnBuffer;
}


#if 0
// Original idea:
// TLE: Brute force to traveral all nodes so TLE....
//
int* findMinHeightTrees(int n, int** edges, int edgesSize, int* edgesColSize, int* returnSize){
  int  *ReturnBuffer;
  int  **Graph;
  int  *GraphCol;
  int  *ColBaseSize;
  int  Index;
  int  Begin;
  int  End;
  int  MinHeight;
  int  Height;
  int  *Current;
  int  CurrentCount;
  int  *Next;
  int  NextCount;
  bool *Record;
  int  RecordCount;
  int  Index1;
  int  Index2;
  int  CurrentValue;
  int  *TmpPtr;
  bool Found;

  ReturnBuffer = (int *)malloc (n * sizeof (int));
  if (n == 1) {
    ReturnBuffer[0] = 0;
    *returnSize = 1;
    return ReturnBuffer;
  }

  *returnSize = 0;
  GraphCol       = (int *)malloc (n * sizeof (int));
  ColBaseSize    = (int *)malloc (n * sizeof (int));
  Graph          = (int **)malloc (n * sizeof (int *));
  for (Index = 0; Index < n; Index++) {
    GraphCol[Index]    = 0;
    ColBaseSize[Index] = 5;
    Graph[Index] = (int *)malloc (ColBaseSize[Index] * sizeof (int));
  }

  //
  // Build Grpah Adjacency List by array.
  //
  for (Index = 0; Index < edgesSize; Index++) {
    Begin = edges[Index][0];
    End   = edges[Index][1];

    if (GraphCol[Begin] == ColBaseSize[Begin]) {
      ColBaseSize[Begin] *= 2;
      Graph[Begin] = realloc (Graph[Begin], ColBaseSize[Begin] * sizeof (int));
    }
    if (GraphCol[End] == ColBaseSize[End]) {
      ColBaseSize[End] *= 2;
      Graph[End] = realloc (Graph[End], ColBaseSize[End] * sizeof (int));
    }
    Graph[Begin][GraphCol[Begin]++] = End;
    Graph[End][GraphCol[End]++] = Begin;
  }
//  PrintDoulbePointer (Graph, n, GraphCol);
  MinHeight = INT_MAX;
  Current = (int *)malloc (n * sizeof (int));
  Next    = (int *)malloc (n * sizeof (int));
  Record  = (bool *)malloc (n * sizeof (bool));
  for (Index = 0; Index < n; Index++) {
    CurrentCount = 1;
    NextCount    = 0;
    Current[0] = Index;
    memset (Record, 0, n);
    Record[Index] = true;
    RecordCount   = 1;
    Height = 1;
    Found = false;
    while (true) {
      for (Index1 = 0; Index1 < CurrentCount; Index1++) {
        CurrentValue = Current[Index1];
//        printf ("The Cunrret value is %d and col size is %d\n", CurrentValue, GraphCol[CurrentValue]);
        for (Index2 = 0; Index2 < GraphCol[CurrentValue]; Index2++) {
          if (!Record[Graph[CurrentValue][Index2]]) {
            Next[NextCount++] = Graph[CurrentValue][Index2];
            Record[Graph[CurrentValue][Index2]] = true;
//            printf ("The record is....\n");
//            PrintArray (Record, n);
            RecordCount++;
          }
        }
      }
      Height++;
      if (Height > MinHeight) {
        Found = true;
        break;
      }
      if (RecordCount == n) {
        if (Height < MinHeight) {
          MinHeight = Height;
          *returnSize = 1;
          ReturnBuffer[*returnSize - 1] = Index;
        } else {
          ReturnBuffer[(*returnSize)++] = Index;
        }
        Found = true;
        break;
      }
      TmpPtr       = Current;
      CurrentCount = NextCount;
      Current      = Next;
      NextCount    = 0;
      Next         = TmpPtr;
//      printf ("The next Current is....\n");
//      PrintArray (Current, CurrentCount);
      if (Found) {
        break;
      }
    }
  }

  for (Index = 0; Index < n; Index++) {
    free (Graph[Index]);
  }
  free (Graph);
  free (GraphCol);
  free (ColBaseSize);
  free (Current);
  free (Next);


  return ReturnBuffer;

}
#endif


void
main (
  void
  )
{
  int Matrix1Temp[3][2] = {{1,0}, {1,2}, {1,3}};
  int **Matrix1;
  int Matrix2Temp[6][2] = {{3,0}, {3,1}, {3,2}, {3,4}, {5,4}};
  int **Matrix2;
  int Matrix3Temp[1][2] = {{0,1}};
  int **Matrix3;
  int EdgeCol;
  int ReturnSize;
  int *ReturnBuffer;
  int Index;

// Input: n = 4, edges = [[1,0],[1,2],[1,3]]
// Output: [1]
// Explanation: As shown, the height of the tree is 1 when the root is the node with label 1 which is the only MHT.
//
// Input: n = 6, edges = [[3,0],[3,1],[3,2],[3,4],[5,4]]
// Output: [3,4]
//
// Input: n = 1, edges = []
// Output: [0]
//
// Input: n = 2, edges = [[0,1]]
// Output: [0,1]

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  EdgeCol = 2;
  ReturnBuffer = findMinHeightTrees (4, Matrix1, 3, &EdgeCol, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Matrix2 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
//  PrintTwoDimensionalArray (Matrix2, 5, 2);

  EdgeCol = 2;
  ReturnBuffer = findMinHeightTrees (6, Matrix2, 5, &EdgeCol, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  EdgeCol = 2;
  ReturnBuffer = findMinHeightTrees (1, NULL, 0, &EdgeCol, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);


  Matrix3 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }

  EdgeCol = 2;
  ReturnBuffer = findMinHeightTrees (2, Matrix3, 1, &EdgeCol, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

}





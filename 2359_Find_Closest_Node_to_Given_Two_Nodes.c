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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void Dfs (int Node, int Dist, int *Memo, int *Edges) {
   int   Next;

   if (Node == -1 || Memo[Node] != -1) {
     return;
   }
   Memo[Node] = Dist;
   Dfs (Edges[Node], Dist + 1, Memo, Edges);

}

int * CreateMemo (int Node, int *Edges, int Size) {
  int   Index;
  int   *Buffer;

  Buffer = malloc (Size * sizeof(int));
  for (Index = 0; Index < Size; Index++) {
    Buffer[Index] = -1;
  }

  Dfs (Node, 0, Buffer, Edges);

  return Buffer;
}

#if 0
int * CreateMemo (int Node, int *Edges, int Size) {
  int   Index;
  int   *Buffer;
  int   Dist;
  int   Next;

  Buffer = malloc (Size * sizeof(int));
  for (Index = 0; Index < Size; Index++) {
    Buffer[Index] = -1;
  }

  Dist = 0;
  for (Next = Node; ; Next = Edges[Next]) {
    //
    // Break directly if encountering cycle....
    //
    if (Buffer[Next] != -1) {
      break;
    }
    //
    // break loop after assigning distance.
    //
    Buffer[Next] = Dist++;
    if (Edges[Next] == -1) {
      break;
    }
  }

  return Buffer;
}
#endif

//
//You are given a directed graph of n nodes numbered from 0 to n - 1, where each node has at most
//one outgoing edge.
//
//The graph is represented with a given 0-indexed array edges of size n, indicating that there is a
//directed edge from node i to node edges[i]. If there is no outgoing edge from i, then edges[i] == -1.
//
//You are also given two integers node1 and node2.
//
//Return the index of the node that can be reached from both node1 and node2, such that the maximum
//between the distance from node1 to that node, and from node2 to that node is minimized. If there
//are multiple answers, return the node with the smallest index, and if no possible answer exists,
//return -1.
//
//Note that edges may contain cycles.
//
// Constraints:
//
// n == edges.length
// 2 <= n <= 10^5
// -1 <= edges[i] < n
// edges[i] != i
// 0 <= node1, node2 < n
//
// Runtime  15    ms  Beats  50.00%
// Memory   23.40 MB  Beats  50.00%
//
int closestMeetingNode(int* edges, int edgesSize, int node1, int node2) {
  int  *Memo1;
  int  *Memo2;
  int  Index;
  int  MinDist;
  int  Res;

  Memo1 = CreateMemo (node1, edges, edgesSize);
  Memo2 = CreateMemo (node2, edges, edgesSize);
  MinDist = INT_MAX;
  Res     = -1;
  for (Index = 0; Index < edgesSize; Index++) {
    if ((Memo1[Index] != -1 && Memo2[Index] != -1) && MAX (Memo1[Index], Memo2[Index]) < MinDist) {
      MinDist = MAX (Memo1[Index], Memo2[Index]);
      Res = Index;
    }
  }
  free (Memo1);
  free (Memo2);
  return Res;
}

void
main (
  void
  )
{
  int  edges1[] = {2,2,3,-1};
  int  edges2[] = {1,2,-1};
  int  Result;

  //
  // Input: edges = [2,2,3,-1], node1 = 0, node2 = 1
  // Output: 2
  // Explanation: The distance from node 0 to node 2 is 1, and the distance from node 1 to node 2 is 1.
  // The maximum of those two distances is 1. It can be proven that we cannot get a node with a smaller maximum distance than 1, so we return node 2.
  // Example 2:
  //
  //
  // Input: edges = [1,2,-1], node1 = 0, node2 = 2
  // Output: 2
  // Explanation: The distance from node 0 to node 2 is 2, and the distance from node 2 to itself is 0.
  // The maximum of those two distances is 2. It can be proven that we cannot get a node with a smaller maximum distance than 2, so we return node 2.
  //


  Result = closestMeetingNode (edges1, sizeof(edges1) /sizeof(int), 0, 1);
  if (Result == 2) {
    printf ("The closestMeetingNode () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected closestMeetingNode () is %d  but it is %d. The test result is failed\n", 2, Result);
  }

  Result = closestMeetingNode (edges2, sizeof(edges2) /sizeof(int), 0, 2);
  if (Result == 2) {
    printf ("The closestMeetingNode () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected closestMeetingNode () is %d  but it is %d. The test result is failed\n", 2, Result);
  }
}
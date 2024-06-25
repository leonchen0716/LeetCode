#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#if 1
struct ListNode {
    int val;
    struct ListNode *next;
};

typedef struct {
  int               *Visited;
  struct ListNode   **Adjacency;
} GRAPH;



int     *ReturnBuffer;
int     UsedSize;


struct ListNode * CreateNode (int Val) {
  struct ListNode *NewNode;

  NewNode = (struct ListNode *)malloc (sizeof(struct ListNode));
  NewNode->val  = Val;
  NewNode->next = NULL;

  return NewNode;
}

GRAPH * InitGraph (int  Count){
  GRAPH  *Graph;
  int    Index;

  Graph = (GRAPH *)malloc (sizeof(GRAPH));

  Graph->Visited   = (int *)calloc (Count, sizeof(int));
  Graph->Adjacency = (struct ListNode **)calloc (Count, sizeof(struct ListNode *));
  return Graph;
}

void AddEdge (GRAPH * Graph, int Couse, int Pre) {
  struct ListNode  *NewNode;

  NewNode = CreateNode (Pre);
  NewNode->next = Graph->Adjacency[Couse];
  Graph->Adjacency[Couse] = NewNode;
}

bool DetectCycle (GRAPH * Graph, int Course) {
  struct ListNode *Node;


  if (Graph->Visited[Course] == 1) {
    return true;
  }
  if (Graph->Visited[Course] == 2) {
    return false;
  }
  if (Graph->Visited[Course] == 0) {
    Graph->Visited[Course] = 1;
  }

  Node = Graph->Adjacency[Course];


  while (Node != NULL) {
    if (DetectCycle (Graph, Node->val)) {
      return true;
    }
    Node = Node->next;
  }
  ReturnBuffer[UsedSize++] = Course;
  Graph->Visited[Course] = 2;
  return false;
}
//
// There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1. You are given an
// array prerequisites where prerequisites[i] = [ai, bi] indicates that you must take course bi first if you
//   want to take course ai.
//
// For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.
// Return the ordering of courses you should take to finish all courses. If there are many valid answers, return
// any of them. If it is impossible to finish all courses, return an empty array.
//
// Input: numCourses = 2, prerequisites = [[1,0]]
// Output: [0,1]
// Explanation: There are a total of 2 courses to take. To take course 1 you should have finished
// course 0. So the correct course order is [0,1].
//
// Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
// Output: [0,2,1,3]
// Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2.
// Both courses 1 and 2 should be taken after you finished course 0.
// So one correct course order is [0,1,2,3]. Another correct ordering is [0,2,1,3].
//
// Input: numCourses = 1, prerequisites = []
// Output: [0]
//
// Runtime: 20 ms
// Memory Usage: 8.6 MB
//
int * findOrder(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize, int* returnSize){
  int     Index;
  GRAPH   *Graph;

  UsedSize = 0;
  ReturnBuffer = malloc (numCourses * sizeof (int));
  Graph = InitGraph (numCourses);
  for (Index = 0; Index < prerequisitesSize; Index++) {
    AddEdge (Graph, prerequisites[Index][0], prerequisites[Index][1]);
  }
  for (Index = 0; Index < prerequisitesSize; Index++) {
    if (DetectCycle (Graph, prerequisites[Index][0])) {
      *returnSize = 0;
      return NULL;
    }
  }
  if (UsedSize < numCourses) {
    for (Index = 0; Index < numCourses; Index++) {
      if (Graph->Visited[Index] != 2) {
        ReturnBuffer[UsedSize++] = Index;
      }
    }
  }
  *returnSize = numCourses;
  return ReturnBuffer;
}
#endif
#if 0
//
// There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1. You are given an
// array prerequisites where prerequisites[i] = [ai, bi] indicates that you must take course bi first if you
//   want to take course ai.
//
// For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.
// Return the ordering of courses you should take to finish all courses. If there are many valid answers, return
// any of them. If it is impossible to finish all courses, return an empty array.
//
// Input: numCourses = 2, prerequisites = [[1,0]]
// Output: [0,1]
// Explanation: There are a total of 2 courses to take. To take course 1 you should have finished
// course 0. So the correct course order is [0,1].
//
// Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
// Output: [0,2,1,3]
// Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2.
// Both courses 1 and 2 should be taken after you finished course 0.
// So one correct course order is [0,1,2,3]. Another correct ordering is [0,2,1,3].
//
// Input: numCourses = 1, prerequisites = []
// Output: [0]
//
// Runtime: 20 ms
// Memory Usage: 8.6 MB
//
int * findOrder(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize, int* returnSize){
  char  *Result;
  char  *Record;
  int   *ReturnBuffer;
  int  FinshCourses;
  int  PreFinshCourses;
  int  Index;
  //
  // Original solution is better. This new solution uses burte force to resovle this problme.
  // Code is easier but performance is worse.
  //
  Result       = calloc (numCourses, sizeof (char));
  Record       = calloc (numCourses, sizeof (char));
  ReturnBuffer = calloc (numCourses, sizeof (int));
  FinshCourses    = 0;
  PreFinshCourses = 0;
  *returnSize = numCourses;
  while (FinshCourses != numCourses) {
    memset (Record, 0, numCourses);
    for (Index = 0; Index < prerequisitesSize; Index++) {
      if (Result[prerequisites[Index][1]] == 1 && Record[prerequisites[Index][0]] != 2) {
        Record[prerequisites[Index][0]] = 1;
      } else {
        Record[prerequisites[Index][0]] = 2;
      }
    }
    for (Index = 0; Index < numCourses; Index++) {
      if (Record[Index] <= 1 && Result[Index] == 0) {
        Result[Index] = 1;
        ReturnBuffer[FinshCourses++] = Index;
      }
    }
    if (FinshCourses == PreFinshCourses) {
      *returnSize = 0;
      break;
    }
    PreFinshCourses = FinshCourses;
  }

  return ReturnBuffer;

}
#endif

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


void
main (
  void
  )
{
  int Matrix1Temp[2][2] = {{1,0}, {0, 1}};
  int **Matrix1;
  int Matrix2Temp[4][2] = {{1,0},{2,0},{3,1},{3,2}};
  int **Matrix2;
  int Index;
  int ReturnSize;
  int *ReturnBuffer;



  Matrix1 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  ReturnBuffer = findOrder (2, Matrix1, 2, NULL, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);


  Matrix2 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ReturnBuffer = findOrder (4, Matrix2, 4, NULL, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);

  ReturnBuffer = findOrder (1, NULL, 0, NULL, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);

}
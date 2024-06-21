#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
struct ListNode {
    int val;
    struct ListNode *next;
};

typedef struct {
  int               *Visited;
  struct ListNode   **Adjacency;
} GRAPH;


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
  Graph->Visited[Course] = 2;
  return false;
}

//
// There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1.
// You are given an array prerequisites where prerequisites[i] = [ai, bi] indicates that you
// must take course bi first if you want to take course ai.
//
// For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.
// Return true if you can finish all courses. Otherwise, return false.
//
// Input: numCourses = 2, prerequisites = [[1,0]]
// Output: true
// Explanation: There are a total of 2 courses to take.
// To take course 1 you should have finished course 0. So it is possible.
//
// Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
// Output: false
// Explanation: There are a total of 2 courses to take.
// To take course 1 you should have finished course 0, and to take course 0 you should also have finished
// course 1. So it is impossible.
//
// Prerequisite condition for this question:
// 1. I never write any graph algorithm code so I need study graph algorithm first.
//    Study graph algorithm from https://www.geeksforgeeks.org/graph-and-its-representations/
//    and using "Adjacency List" to implement solution.
// 2. refer the solution from
//    https://leetcode.com/problems/course-schedule/discuss/1041713/Solution-in-c-Using-khan's-Algorithm
//
bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize){
  int     Index;
  GRAPH   *Graph;

  Graph = InitGraph (numCourses);
  for (Index = 0; Index < prerequisitesSize; Index++) {
    AddEdge (Graph, prerequisites[Index][0], prerequisites[Index][1]);
  }
  for (Index = 0; Index < prerequisitesSize; Index++) {
    if (DetectCycle (Graph, prerequisites[Index][0])) {
      return false;
    }
  }
  return true;
}
#endif
//
// There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1.
// You are given an array prerequisites where prerequisites[i] = [ai, bi] indicates that you
// must take course bi first if you want to take course ai.
//
// For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.
// Return true if you can finish all courses. Otherwise, return false.
//
// Input: numCourses = 2, prerequisites = [[1,0]]
// Output: true
// Explanation: There are a total of 2 courses to take.
// To take course 1 you should have finished course 0. So it is possible.
//
// Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
// Output: false
// Explanation: There are a total of 2 courses to take.
// To take course 1 you should have finished course 0, and to take course 0 you should also have finished
// course 1. So it is impossible.
//
// Prerequisite condition for this question:
// 1. I never write any graph algorithm code so I need study graph algorithm first.
//    Study graph algorithm from https://www.geeksforgeeks.org/graph-and-its-representations/
//    and using "Adjacency List" to implement solution.
// 2. refer the solution from
//    https://leetcode.com/problems/course-schedule/discuss/1041713/Solution-in-c-Using-khan's-Algorithm
//
bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize){
  char  *Result;
  char  *Record;
  int  FinshCourses;
  int  PreFinshCourses;
  int  Index;
  //
  // Original solution is better. This new solution uses burte force to resovle this problme.
  // Code is easier but performance is worse.
  //
  Result = calloc (numCourses, sizeof (char));
  Record = calloc (numCourses, sizeof (char));
  FinshCourses    = 0;
  PreFinshCourses = 0;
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
        FinshCourses++;
      }
    }
    if (FinshCourses == PreFinshCourses) {
      return false;
    }
    PreFinshCourses = FinshCourses;
  }

  return true;

}


void
main (
  void
  )
{
  int Matrix1Temp[2][2] = {{1,0}, {0, 1}};
  int **Matrix1;
  int Matrix2Temp[1][2] = {{1,0}};
  int **Matrix2;
  int Matrix3Temp[3][2] = {{1,0},{1,2},{0,1}};
  int **Matrix3;
  int Index;

  Matrix1 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  printf ("Can finish course ? %s\n", canFinish (2, Matrix1, 2, NULL) ? "True" : "False");

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  printf ("Can finish course ? %s\n", canFinish (2, Matrix2, 1, NULL) ? "True" : "False");

  Matrix3 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }
  printf ("Can finish course ? %s\n", canFinish (3, Matrix3, 3, NULL) ? "True" : "False");
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#if 0
int Cmp (const void * a,  const void * b) {
  return *(int *)a - *(int *)b;
}
//
// Given a characters array tasks, representing the tasks a CPU needs to do,
// where each letter represents a different task. Tasks could be done in any
// order. Each task is done in one unit of time. For each unit of time, the
// CPU could complete either one task or just be idle.
//
// However, there is a non-negative integer n that represents the cooldown period
// between two same tasks (the same letter in the array), that is that there must
// be at least n units of time between any two same tasks.
//
// Return the least number of units of times that the CPU will take to finish all
// the given tasks.
//
// Runtime: 51 ms
// Memory Usage: 6.4 MB
//
int leastInterval(char* tasks, int tasksSize, int n){
  //
  // Refer to solution from https://leetcode.com/problems/task-scheduler/discuss/104496/concise-java-solution-on-time-o26-space
  //
  // ex1: ["A","A","A","B","B","B"] n is 2
  // A is most frequency.
  // 1. the sequence is A##A##A
  // 2. put B AB#AB#AB
  //    Result is 8 = (max - 1) * (n + 1) + MaxCount = (3 - 1) * (2 + 1) + 2
  // ex2: ["A","A","A","B","B","B","B"] n is 2
  // B is most frequency.
  // 1. the sequence is B##B##B##B
  // 2. put A BA#BA#BA#B
  // 10 = (4 - 1) * 3 + 1
  //
  //
  int   Record[26] = {0};
  int   Max;
  int   Result;
  int   Index;

  for (Index = 0; Index < tasksSize; Index++) {
    Record[tasks[Index] - 'A']++;
  }
  qsort (Record, 26, sizeof (int), Cmp);
  Max   = Record[25];
  Index = 25;
  while (Index >= 0 && Record[Index] == Max) {
    Index--;
  }
  Result = (Max - 1) * (n + 1) + 25 - Index;
  if (Result < tasksSize) {
    Result = tasksSize;
  }
  return Result;
}
#endif
//
// Given a characters array tasks, representing the tasks a CPU needs to do,
// where each letter represents a different task. Tasks could be done in any
// order. Each task is done in one unit of time. For each unit of time, the
// CPU could complete either one task or just be idle.
//
// However, there is a non-negative integer n that represents the cooldown period
// between two same tasks (the same letter in the array), that is that there must
// be at least n units of time between any two same tasks.
//
// Return the least number of units of times that the CPU will take to finish all
// the given tasks.
//
// Runtime: 60 ms
// Memory Usage: 6.4 MB
//
int leastInterval(char* tasks, int tasksSize, int n){
  //
  // Refer to solution from https://leetcode.com/problems/task-scheduler/discuss/104496/concise-java-solution-on-time-o26-space
  //
  // ex1: ["A","A","A","B","B","B"] n is 2
  // A is most frequency.
  // 1. the sequence is A##A##A
  // 2. put B AB#AB#AB
  //    Result is 8 = (max - 1) * (n + 1) + MaxCount = (3 - 1) * (2 + 1) + 2
  // ex2: ["A","A","A","B","B","B","B"] n is 2
  // B is most frequency.
  // 1. the sequence is B##B##B##B
  // 2. put A BA#BA#BA#B
  // 10 = (4 - 1) * 3 + 1
  //
  //
  int   Record[26] = {0};
  int   Max;
  int   MaxCount;
  int   Result;
  int   Index;

  for (Index = 0; Index < tasksSize; Index++) {
    Record[tasks[Index] - 'A']++;
  }
  Max = 0;
  for (Index = 0; Index < 26; Index++) {
    if (Max < Record[Index]) {
      Max = Record[Index];
    }
  }
  MaxCount = 0;
  for (Index = 0; Index < 26; Index++) {
    if (Max == Record[Index]) {
      MaxCount++;
    }
  }

  Result = (Max - 1) * (n + 1) + MaxCount;
  if (Result < tasksSize) {
    Result = tasksSize;
  }
  return Result;
}
//
// Example 1:
//
// Input: tasks = ["A","A","A","B","B","B"], n = 2
// Output: 8
// Explanation:
// A -> B -> idle -> A -> B -> idle -> A -> B
// There is at least 2 units of time between any two same tasks.
// Example 2:
//
// Input: tasks = ["A","A","A","B","B","B"], n = 0
// Output: 6
// Explanation: On this case any permutation of size 6 would work since n = 0.
// ["A","A","A","B","B","B"]
// ["A","B","A","B","A","B"]
// ["B","B","B","A","A","A"]
// ...
// And so on.
// Example 3:
//
// Input: tasks = ["A","A","A","A","A","A","B","C","D","E","F","G"], n = 2
// Output: 16
// Explanation:
// One possible solution is
// A -> B -> C -> A -> D -> E -> A -> F -> G -> A -> idle -> idle -> A -> idle -> idle -> A
//
void
main (
  void
  )
{
  char  Nums1[6] = {'A','A','A','B','B','B'};
  char  Nums2[6] = {'A','A','A','B','B','B'};
  char  Nums3[12] = {'A','A','A','A','A','A','B','C','D','E','F','G'};

  printf ("leastInterval is %d\n", leastInterval (Nums1, 6, 2));
  printf ("leastInterval is %d\n", leastInterval (Nums2, 6, 0));
  printf ("leastInterval is %d\n", leastInterval (Nums3, 12, 2));
}
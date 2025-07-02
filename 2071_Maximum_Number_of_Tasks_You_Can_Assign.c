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


#define MIN(a,b) ((a) < (b)) ? (a) : (b)

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


#if 0
//
// TLE in case 25
//
//
//
// You have n tasks and m workers. Each task has a strength requirement stored in a 0-indexed integer array tasks,
// with the ith task requiring tasks[i] strength to complete. The strength of each worker is stored in a 0-indexed
// integer array workers, with the jth worker having workers[j] strength. Each worker can only be assigned to a single
// task and must have a strength greater than or equal to the task's strength requirement (i.e., workers[j] >= tasks[i]).
//
// Additionally, you have pills magical pills that will increase a worker's strength by strength. You can decide which
// workers receive the magical pills, however, you may only give each worker at most one magical pill.
//
// Given the 0-indexed integer arrays tasks and workers and the integers pills and strength, return the maximum number
// of tasks that can be completed.
//
// Constraints:
//
// n == tasks.length
// m == workers.length
// 1 <= n, m <= 5 * 10^4
// 0 <= pills <= m
// 0 <= tasks[i], workers[j], strength <= 10^9
//
int maxTaskAssign(int* tasks, int tasksSize, int* workers, int workersSize, int pills, int strength) {
  int   Left;
  int   Right;
  int   Index;
  int   *WorkStart;
  int   Mid;
  int   *Record;
  int   Length;
  int   PillToTry;
  int   Strongest;
  int   Weakest;
  int   Start;
  bool  CanAssign;


  qsort (tasks,   tasksSize,   sizeof(int), Cmp);
  qsort (workers, workersSize, sizeof(int), Cmp);
  Length = MIN (tasksSize, workersSize);
  Record = malloc (Length * sizeof(int));
  Left  = 0;
  Right = Length;
//  printf ("Length is %d\n", Length);

  while (Left < Right) {
    Mid = (Left + Right + 1) / 2;
//    printf ("Mid is %d\n", Mid);
    CanAssign = true;
    WorkStart = workers + (workersSize - Mid);
//    printf ("The workers is .....\n");
//    PrintArray (WorkStart, Mid);
//    printf ("The Task is .....\n");
//    PrintArray (tasks, Mid);
    PillToTry = pills;
    Strongest = Mid - 1;
    Weakest   = Strongest;
    for (Index = 0; Index < Mid; Index++) {
      while (Record[Strongest] == 1) {
        Strongest--;
      }
//      printf ("The Strongest is %d\n", Strongest);
      if (WorkStart[Strongest] >= tasks[Mid - Index - 1]) {
        Record[Strongest] = 1;
      } else if (PillToTry > 0) {
        for (Start = 0; Start <= Weakest; Start++) {
          if (Record[Start] == 0 && WorkStart[Start] + strength >= tasks[Mid - Index - 1]) {
            Record[Start] = 1;
            Weakest = Start;
            PillToTry--;
            break;
          }
        }

        if (Start > Weakest) {
          for (Start = Weakest; Start <= Strongest; Start++) {
            if (Record[Start] == 0 && WorkStart[Start] + strength >= tasks[Mid - Index - 1]) {
              Record[Start] = 1;
              PillToTry--;
              break;
            }
          }
          if (Start > Strongest) {
            CanAssign = false;
            break;
          }
        }

      } else {
        CanAssign = false;
        break;
      }
    }
//    printf ("CanAssign = %s\n", CanAssign ? "TRUE" : "FALSE");
    if (CanAssign) {
      Left = Mid;
    } else {
      Right = Mid - 1;
    }
//    printf ("Left is %d and Right is %d\n", Left, Right);
  }

  return Left;
}
#endif
#if 0
//
// TLE in case 25
//
//
//
// You have n tasks and m workers. Each task has a strength requirement stored in a 0-indexed integer array tasks,
// with the ith task requiring tasks[i] strength to complete. The strength of each worker is stored in a 0-indexed
// integer array workers, with the jth worker having workers[j] strength. Each worker can only be assigned to a single
// task and must have a strength greater than or equal to the task's strength requirement (i.e., workers[j] >= tasks[i]).
//
// Additionally, you have pills magical pills that will increase a worker's strength by strength. You can decide which
// workers receive the magical pills, however, you may only give each worker at most one magical pill.
//
// Given the 0-indexed integer arrays tasks and workers and the integers pills and strength, return the maximum number
// of tasks that can be completed.
//
// Constraints:
//
// n == tasks.length
// m == workers.length
// 1 <= n, m <= 5 * 10^4
// 0 <= pills <= m
// 0 <= tasks[i], workers[j], strength <= 10^9
//
// Runtime  71     ms Beats  80.00%
// Memory   15.89  MB Beats  -%
//
int maxTaskAssign(int* tasks, int tasksSize, int* workers, int workersSize, int pills, int strength) {
  int   Left;
  int   Right;
  int   Index;
  int   *WorkStart;
  int   *Record;
  int   Mid;
  int   Length;
  int   PillToTry;
  int   Strongest;
  int   Weakest;
  bool  CanAssign;
  int   Cnt;


  qsort (tasks,   tasksSize,   sizeof(int), Cmp);
  qsort (workers, workersSize, sizeof(int), Cmp);
  Length = MIN (tasksSize, workersSize);
  Record = malloc (Length * sizeof(int));
  Left  = 0;
  Right = Length;
  while (Left < Right) {
    Mid = (Left + Right + 1) / 2;
    CanAssign = true;
    WorkStart = workers + (workersSize - Mid);
    PillToTry = pills;
    Weakest   = Mid - 1;
    Strongest = Mid - 1;
    Cnt = Mid;
    for (Index = Mid - 1; Index >= 0; Index--) {
      while (Cnt > 0 && WorkStart[Cnt - 1] + strength >= tasks[Index]) {
        Record[Weakest] = WorkStart[Cnt - 1];
        Weakest--;
        Cnt--;
      }
      if (Weakest == Strongest) {
        CanAssign = false;
        break;
      }
      if (Record[Strongest] >= tasks[Index]) {
        Strongest--;
      } else if (PillToTry > 0) {
        Weakest++;
        PillToTry--;
      } else {
        CanAssign = false;
        break;
      }
    }
    if (CanAssign) {
      Left = Mid;
    } else {
      Right = Mid - 1;
    }
  }

  return Left;
}
#endif

#if 0
//
// Copy solution from https://leetcode.com/problems/maximum-number-of-tasks-you-can-assign/solutions/6703973/solution-only-in-c/
// and it get passed.
//
int compareAsc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int compareDesc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

// Deque simulation using array
typedef struct {
    int *data;
    int front;
    int back;
} Deque;

void initDeque(Deque *dq, int size) {
    dq->data = (int *)malloc(size * sizeof(int));
    dq->front = 0;
    dq->back = 0;
}

void pushBack(Deque *dq, int val) {
    dq->data[dq->back++] = val;
}

int popFront(Deque *dq) {
    return dq->data[dq->front++];
}

int popBack(Deque *dq) {
    return dq->data[--dq->back];
}

bool isEmpty(Deque *dq) {
    return dq->front == dq->back;
}

void resetDeque(Deque *dq) {
    dq->front = 0;
    dq->back = 0;
}

void freeDeque(Deque *dq) {
    free(dq->data);
}

bool cannot_complete(int *tasks, int *workers, int numTasks, int pills, int strength) {
    Deque dq;
    initDeque(&dq, numTasks);

    int cnt = 0;
    for (int i = numTasks - 1; i >= 0; i--) {
        while (cnt < numTasks && tasks[cnt] <= workers[i] + strength) {
            pushBack(&dq, tasks[cnt]);
            cnt++;
        }

        if (isEmpty(&dq)) {
            freeDeque(&dq);
            return true;
        }

        if (workers[i] >= dq.data[dq.front]) {
            popFront(&dq);
        } else if (pills > 0) {
            popBack(&dq);
            pills--;
        } else {
            freeDeque(&dq);
            return true;
        }
    }

    freeDeque(&dq);
    return false;
}

int maxTaskAssign(int* tasks, int tasksSize, int* workers, int workersSize, int pills, int strength) {
    qsort(tasks, tasksSize, sizeof(int), compareAsc);
    qsort(workers, workersSize, sizeof(int), compareDesc);

    int left = 0;
    int right = tasksSize < workersSize ? tasksSize : workersSize;

    while (left < right) {
        int mid = (left + right + 1) / 2;
        if (!cannot_complete(tasks, workers, mid, pills, strength)) {
            left = mid;
        } else {
            right = mid - 1;
        }
    }

    return left;
}
#endif

bool CanAssign (int* tasks, int tasksSize, int* workers, int workersSize, int *Record, int Mid, int pills, int strength) {
  int   *WorkStart;
  int   PillToTry;
  int   Strongest;
  int   Weakest;
  int   Cnt;
  int   Index;

  WorkStart = workers + (workersSize - Mid);
  PillToTry = pills;
  Weakest   = Mid - 1;
  Strongest = Mid - 1;
  Cnt       = Mid;
  for (Index = Mid - 1; Index >= 0; Index--) {
    while (Cnt > 0 && WorkStart[Cnt - 1] + strength >= tasks[Index]) {
      Record[Weakest] = WorkStart[Cnt - 1];
      Weakest--;
      Cnt--;
    }
    if (Weakest == Strongest) {
      return false;
    }
    if (Record[Strongest] >= tasks[Index]) {
      Strongest--;
    } else if (PillToTry > 0) {
      Weakest++;
      PillToTry--;
    } else {
      return false;
    }
  }
  return true;
}
//
// TLE in case 25
//
//
//
// You have n tasks and m workers. Each task has a strength requirement stored in a 0-indexed integer array tasks,
// with the ith task requiring tasks[i] strength to complete. The strength of each worker is stored in a 0-indexed
// integer array workers, with the jth worker having workers[j] strength. Each worker can only be assigned to a single
// task and must have a strength greater than or equal to the task's strength requirement (i.e., workers[j] >= tasks[i]).
//
// Additionally, you have pills magical pills that will increase a worker's strength by strength. You can decide which
// workers receive the magical pills, however, you may only give each worker at most one magical pill.
//
// Given the 0-indexed integer arrays tasks and workers and the integers pills and strength, return the maximum number
// of tasks that can be completed.
//
// Constraints:
//
// n == tasks.length
// m == workers.length
// 1 <= n, m <= 5 * 10^4
// 0 <= pills <= m
// 0 <= tasks[i], workers[j], strength <= 10^9
//
// Runtime  67    ms  Beats  65.71%
// Memory   15.73 MB  Beats  37.14%
//
int maxTaskAssign(int* tasks, int tasksSize, int* workers, int workersSize, int pills, int strength) {
  int   Left;
  int   Right;
  int   Index;
  int   *WorkStart;
  int   *Record;
  int   Mid;
  int   Length;

  qsort (tasks,   tasksSize,   sizeof(int), Cmp);
  qsort (workers, workersSize, sizeof(int), Cmp);
  Length = MIN (tasksSize, workersSize);
  Record = malloc (Length * sizeof(int));
  Left  = 0;
  Right = Length;
  //
  //  For example can assign 0, 1, 2, 3 or 4 tasks,
  //  ------------------------------------------------
  //  Tasks           0 1  2  3  4  5  6  8  9 10
  //  cannot assign   0 0  0  0  0  1  1  1  1  1
  //  Left start with 0, right start with 10.
  //  Finally, Left = 5, Right = 4.
  //

  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if (!CanAssign (tasks, tasksSize, workers, workersSize, Record, Mid, pills, strength)) {
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return Right;
}

int
main (
  void
  )
{
  int         Result;
  int         Logs1[3] =   {3,2,1};
  int         Logs2[2] =   {5,4};
  int         Logs3[3] =   {10,15,30};
  int         Work1[3] =   {0,3,3};
  int         Work2[3] =   {0,0,0};
  int         Work3[5] =   {0,10,10,10,10};
  int         Logs4[] =   {5181,2717,7678,7730,5931,8066,2266,5873,3645,6636,3308,2848,2082,7158,5398,4030,4942,1723,6614,5165,8086,7526,9503,2051,5305,6606,7514,5078,1149,5782,4717,5969,4966,1292,4370,3863,4111,1140,2980,5295,5347,8700,2833,6750,2352,7604,6305,2697,7501,7719,7955,7901,1779,6850,6456,1040,9230,2712,8129,9875,9385,1814,8167,2960,9191,3588,7339,2255,5314,2873,3294,5375,6745,5984,9717,4983,2558,8075,7988,6490,4499,7236,2097,8097,2923,2972,8609,8993,6354,6502,3340,1666,1281,9703,8869,5274,8150,5270,3437,3171,7423,5865,1995,7002,8550,9908,7114,8777,1250,5855,3501,9316,5380,3877};
  int         Work4[] =   {2167,4646,1582,1102,2113,1258,4341,3193,3136,4096,3311,1501,3499,1815,1282,4914,772,4785,2632,1223,3479,3010,3505,1613,4257,1192,2918,2664,4274,4036,1039,1250,4713,3443,4514,4117,3400,3825,1782,3552,2386,865,2290,3618,793,1297,908,2187,3273,4531,3859,605,4274,3951,583,1135,2802,3585,727,2359,4011,4071,2035,4775,764,4702,2050,3304,3876,3772,4946,4371,1993,4746,1124,1221,1368,831,2337,506,951,3874,3094,2744,4258,4704,3229,1015,4876,1893,3098,4464,4189,4201,3986,3673,4126,2424,4280,2780,1748,1650,1591,753,3392,2498,835,608,1746,1243,3778,1382,4207,1909,832,4501,781,1274,973,4966,1873,2512,3644,3244,1120,4979,3945,1481,2172,4410,3572,4597,3414,4306,4714,4047,3239,4557,3226,3273,4997,3374};
  //
  // Example 1:
  //
  // Input: tasks = [3,2,1], workers = [0,3,3], pills = 1, strength = 1
  // Output: 3
  // Explanation:
  // We can assign the magical pill and tasks as follows:
  // - Give the magical pill to worker 0.
  // - Assign worker 0 to task 2 (0 + 1 >= 1)
  // - Assign worker 1 to task 1 (3 >= 2)
  // - Assign worker 2 to task 0 (3 >= 3)
  // Example 2:
  //
  // Input: tasks = [5,4], workers = [0,0,0], pills = 1, strength = 5
  // Output: 1
  // Explanation:
  // We can assign the magical pill and tasks as follows:
  // - Give the magical pill to worker 0.
  // - Assign worker 0 to task 0 (0 + 5 >= 5)
  // Example 3:
  //
  // Input: tasks = [10,15,30], workers = [0,10,10,10,10], pills = 3, strength = 10
  // Output: 2
  // Explanation:
  // We can assign the magical pills and tasks as follows:
  // - Give the magical pill to worker 0 and worker 1.
  // - Assign worker 0 to task 0 (0 + 10 >= 10)
  // - Assign worker 1 to task 1 (10 + 10 >= 15)
  // The last pill is not given because it will not make any worker strong enough for the last task.
  //
  printf ("\n\n");

  Result = maxTaskAssign (Logs1, sizeof (Logs1) / sizeof (int), Work1, sizeof (Work1) / sizeof (int), 1, 1);
  if (Result == 3) {
    printf ("The maxTaskAssign is 3 and result is passed.\n");
  } else {
    printf ("The maxTaskAssign is 3 but the result is %d so it is failed.\n", Result);
  }

  Result = maxTaskAssign (Logs2, sizeof (Logs2) / sizeof (int), Work2, sizeof (Work2) / sizeof (int), 1, 5);
  if (Result == 1) {
    printf ("The maxTaskAssign is 1 and result is passed.\n");
  } else {
    printf ("The maxTaskAssign is 1 but the result is %d so it is failed.\n", Result);
  }

  Result = maxTaskAssign (Logs3, sizeof (Logs3) / sizeof (int), Work3, sizeof (Work3) / sizeof (int), 3, 10);
  if (Result == 2) {
    printf ("The maxTaskAssign is 2 and result is passed.\n");
  } else {
    printf ("The maxTaskAssign is 2 but the result is %d so it is failed.\n", Result);
  }

  Result = maxTaskAssign (Logs4, sizeof (Logs4) / sizeof (int), Work4, sizeof (Work4) / sizeof (int), 139, 2075);
  if (Result == 77) {
    printf ("The maxTaskAssign is 77 and result is passed.\n");
  } else {
    printf ("The maxTaskAssign is 77 but the result is %d so it is failed.\n", Result);
  }

}
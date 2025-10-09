#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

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

void
PrintlldArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}
#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
//You are given two integer arrays, skill and mana, of length n and m, respectively.
//
//In a laboratory, n wizards must brew m potions in order. Each potion has a mana capacity mana[j] and must pass through all the wizards sequentially to be brewed properly. The time taken by the ith wizard on the jth potion is timeij = skill[i] * mana[j].
//
//Since the brewing process is delicate, a potion must be passed to the next wizard immediately after the current wizard completes their work. This means the timing must be synchronized so that each wizard begins working on a potion exactly when it arrives.
//
//Return the minimum amount of time required for the potions to be brewed properly.
//
//
// Constraints:
//
// n == skill.length
// m == mana.length
// 1 <= n, m <= 5000
// 1 <= mana[i], skill[i] <= 5000
//
// Runtime  406   ms  Beats  -%
// Memory   10.54 MB  Beats  -%
//
long long minTime(int* skill, int skillSize, int* mana, int manaSize) {
  long long   *Start;
  long long   Spend;
  long long   *Acc;
  long long   MaxStart;
  long long   Res;
  //
  // "Start" array to store the start time of every wizard. all of the value is 0 at first loop.
  // "Spend" local variable to store spend time for every wizard and it is skill[j] * mana[i].
  // Calculate the MaxStart time and we can use it to get the start time at next loop and it is the finish time in this loop.
  //
  Start = calloc (skillSize, sizeof (long long));
  Acc   = malloc (skillSize * sizeof (long long));
  for (int i = 0; i < manaSize; i++) {
    MaxStart = 0;
    for (int j = 0; j < skillSize; j++) {
      Spend    = skill[j] * mana[i];
      Acc[j]   = Spend + (j <= 0 ? 0 : Acc[j - 1]);
      MaxStart = MAX (MaxStart, Start[j] - (j <= 0 ? 0 : Acc[j - 1]));
    }
    for (int j = 0; j < skillSize; j++) {
      Start[j] = MaxStart + Acc[j];
    }
  }
  Res = Start[skillSize - 1];
  free (Acc);
  free (Start);
  return Res;
}
#endif
#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
//You are given two integer arrays, skill and mana, of length n and m, respectively.
//
//In a laboratory, n wizards must brew m potions in order. Each potion has a mana capacity mana[j] and must pass through all the wizards sequentially to be brewed properly. The time taken by the ith wizard on the jth potion is timeij = skill[i] * mana[j].
//
//Since the brewing process is delicate, a potion must be passed to the next wizard immediately after the current wizard completes their work. This means the timing must be synchronized so that each wizard begins working on a potion exactly when it arrives.
//
//Return the minimum amount of time required for the potions to be brewed properly.
//
//
// Constraints:
//
// n == skill.length
// m == mana.length
// 1 <= n, m <= 5000
// 1 <= mana[i], skill[i] <= 5000
//
// Runtime  313   ms  Beats  -%
// Memory   10.36 MB  Beats  -%
//
long long minTime(int* skill, int skillSize, int* mana, int manaSize) {
  long long   *Start;
  long long   Acc;
  long long   MaxStart;
  long long   Res;
  //
  // "Start" array to store the start time of every wizard. all of the value is 0 at first loop.
  // "Spend" local variable to store spend time for every wizard and it is skill[j] * mana[i].
  // Calculate the MaxStart time and we can use it to get the start time at next loop and it is the finish time in this loop.
  //
  Start = calloc (skillSize + 1, sizeof (long long));
  for (int i = 0; i < manaSize; i++) {
    MaxStart = 0;
    Acc      = 0;
    for (int j = 0; j < skillSize; j++) {
      if (MaxStart < Start[j] - Acc) {
        MaxStart = Start[j] - Acc;
      }
      Acc += skill[j] * mana[i];
      Start[j] = Acc;
    }
    for (int j = 0; j < skillSize; j++) {
      Start[j] += MaxStart;
    }
  }
  Res = Start[skillSize - 1];
  free (Start);
  return Res;
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
//You are given two integer arrays, skill and mana, of length n and m, respectively.
//
//In a laboratory, n wizards must brew m potions in order. Each potion has a mana capacity mana[j] and must pass through all the wizards sequentially to be brewed properly. The time taken by the ith wizard on the jth potion is timeij = skill[i] * mana[j].
//
//Since the brewing process is delicate, a potion must be passed to the next wizard immediately after the current wizard completes their work. This means the timing must be synchronized so that each wizard begins working on a potion exactly when it arrives.
//
//Return the minimum amount of time required for the potions to be brewed properly.
//
//
// Constraints:
//
// n == skill.length
// m == mana.length
// 1 <= n, m <= 5000
// 1 <= mana[i], skill[i] <= 5000
//
// Runtime  313   ms  Beats  -%
// Memory   10.36 MB  Beats  -%
//
long long minTime(int* skill, int skillSize, int* mana, int manaSize) {
  long long   *Done;
  long long   Res;
  //
  // Solution from https://leetcode.com/problems/find-the-minimum-amount-of-time-to-brew-potions/solutions/6568581/back-and-forth/?envType=daily-question&envId=2025-10-09
  //
  // We calculate the time to make the first potion.
  //
  // While doing that, we track when each wizard is done working on the potion.
  //
  // For the second potion, the wizard i + 1 can start working when:
  //
  // wizard i + 1 is done with the first potion
  // wizard i is done with the second potion.
  // that is, max(done[i + 1], done[i]).
  // Now, we need to make sure there are no delays.
  //
  // For that, we go back from the last to the first wizard, and adjust done times to remove any slack.
  //
  // Complexity
  //
  // Time: O(n * m)
  // Memory: O(n)
  //

  //
  // Calulate the minmum time to finish task first.
  // and go back from end to start to calculate Done time in this loop and it will be the start time in next loop.
  //
  Done = calloc (skillSize + 1, sizeof (long long));
  for (int i = 0; i < manaSize; i++) {
    for (int j = 0; j < skillSize; j++) {
      Done[j + 1] = MAX(Done[j + 1], Done[j]) + mana[i] * skill[j];
    }
    for (int j = skillSize - 1; j > 0; j--) {
      Done[j] = Done[j + 1] - mana[i] * skill[j];
    }
  }
  Res = Done[skillSize];
  free (Done);
  return Res;
}

int
main (
  void
  )
{
  long long   Result;
  int         skill1[] = {1,5,2,4};
  int         skill2[] = {1,1,1};
  int         skill3[] = {1,2,3,4};
  int         mana1[] = {5,1,4,2};
  int         mana2[] = {1,1,1};
  int         mana3[] = {1,2};

  //
  //
  // Example 1:
  //
  // Input: skill = [1,5,2,4], mana = [5,1,4,2]
  //
  // Output: 110
  //
  // Explanation:
  //
  // Potion Number	Start time	Wizard 0 done by	Wizard 1 done by	Wizard 2 done by	Wizard 3 done by
  // 0	0	5	30	40	60
  // 1	52	53	58	60	64
  // 2	54	58	78	86	102
  // 3	86	88	98	102	110
  // As an example for why wizard 0 cannot start working on the 1st potion before time t = 52, consider the case where the wizards started preparing the 1st potion at time t = 50. At time t = 58, wizard 2 is done with the 1st potion, but wizard 3 will still be working on the 0th potion till time t = 60.
  //
  // Example 2:
  //
  // Input: skill = [1,1,1], mana = [1,1,1]
  //
  // Output: 5
  //
  // Explanation:
  //
  // Preparation of the 0th potion begins at time t = 0, and is completed by time t = 3.
  // Preparation of the 1st potion begins at time t = 1, and is completed by time t = 4.
  // Preparation of the 2nd potion begins at time t = 2, and is completed by time t = 5.
  // Example 3:
  //
  // Input: skill = [1,2,3,4], mana = [1,2]
  //
  // Output: 21
  //
  printf ("\n\n");
  Result = minTime (skill1, sizeof (skill1) / sizeof (int), mana1, sizeof (mana1) / sizeof (int));
  if (Result == 110LL) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 110LL, Result);
  }


  Result = minTime (skill2, sizeof (skill2) / sizeof (int), mana2, sizeof (mana2) / sizeof (int));
  if (Result == 5LL) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 5LL, Result);
  }


  Result = minTime (skill3, sizeof (skill3) / sizeof (int), mana3, sizeof (mana3) / sizeof (int));
  if (Result == 21LL) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 21LL, Result);
  }

  return 0;
}
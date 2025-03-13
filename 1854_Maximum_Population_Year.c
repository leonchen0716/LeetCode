#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
//
// You are given an integer array nums of length n and a 2D array queries, where queries[i] = [li, ri].
//
// For each queries[i]:
//
// Select a subset of indices within the range [li, ri] in nums.
// Decrement the values at the selected indices by 1.
// A Zero Array is an array where all elements are equal to 0.
//
// Return true if it is possible to transform nums into a Zero Array after processing all the queries sequentially, otherwise return false.
//
//  Constraints:
//
//  1 <= logs.length <= 100
//  1950 <= birthi < deathi <= 2050
//
// Runtime 0    ms       Beats 100.00%
// Memory  10.32 MB      Beats 14.77%
//
//

int maximumPopulation(int** logs, int logsSize, int* logsColSize) {
  int Years[2051] = {0};
  int Index;
  int MaxNum;
  int MaxYear;

  for (Index = 0; Index < logsSize; Index++) {
    Years[logs[Index][0]]++;
    Years[logs[Index][1]]--;
  }

  MaxNum     = 0;
  MaxYear    = 1950;
  for (Index = 1950; Index < 2051; Index++) {
    Years[Index] += Years[Index - 1];
    if (MaxNum < Years[Index]) {
      MaxNum  = Years[Index];
      MaxYear = Index;
    }
  }
  return MaxYear;
}
#endif
//
// You are given an integer array nums of length n and a 2D array queries, where queries[i] = [li, ri].
//
// For each queries[i]:
//
// Select a subset of indices within the range [li, ri] in nums.
// Decrement the values at the selected indices by 1.
// A Zero Array is an array where all elements are equal to 0.
//
// Return true if it is possible to transform nums into a Zero Array after processing all the queries sequentially, otherwise return false.
//
//  Constraints:
//
//  1 <= logs.length <= 100
//  1950 <= birthi < deathi <= 2050
//
// Runtime 0    ms       Beats 100.00%
// Memory  9.39 MB       Beats 97.73%
//
//
int maximumPopulation(int** logs, int logsSize, int* logsColSize) {
  int Years[102] = {0};
  int Index;
  int MaxNum;
  int MaxYear;

  for (Index = 0; Index < logsSize; Index++) {
    Years[logs[Index][0] - 1949]++;
    Years[logs[Index][1] - 1949]--;
  }

  MaxNum     = 0;
  MaxYear    = 1950;
  for (Index = 1; Index < 102; Index++) {
    Years[Index] += Years[Index - 1];
    if (MaxNum < Years[Index]) {
      MaxNum  = Years[Index];
      MaxYear = Index + 1949;
    }
  }
  return MaxYear;
}


int
main (
  void
  )
{
  int Number;
  int Cols;
  int Index;
  int Logs1[2][2] = {{1993,1999},{2000,2010}};
  int Logs2[3][2] = {{1950,1961},{1960,1971},{970,1981}};
  int **Logs;


  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = maximumPopulation ((int **)Logs, 2, &Cols);
  if (Number == 1993) {
    printf ("The nubmer of max population is %d and result is passed.\n", Number);
  } else {
    printf ("TThe nubmer of max population is  %d and result is failed. The result should be 1993.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  Number = maximumPopulation ((int **)Logs, 3, &Cols);
  if (Number == 1960) {
    printf ("The nubmer of max population is %d and result is passed.\n", Number);
  } else {
    printf ("TThe nubmer of max population is  %d and result is failed. The result should be 1960.\n", Number);
  }

  return 0;
}
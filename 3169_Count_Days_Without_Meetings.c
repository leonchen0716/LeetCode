#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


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

int cmp(const void *a, const void *b)
{
 return (*(int **)a)[0] - (*(int **)b)[0];
}
// 
// You are given a positive integer days representing the total number of days an employee is available 
// for work (starting from day 1). You are also given a 2D array meetings of size n where, meetings[i] = [start_i, end_i] 
// represents the starting and ending days of meeting i (inclusive).
// 
// Return the count of days when the employee is available for work but no meetings are scheduled.
// 
// Note: The meetings may overlap.
// 
// Constraints:
// 
// 1 <= days <= 10^9
// 1 <= meetings.length <= 10^5
// meetings[i].length == 2
// 1 <= meetings[i][0] <= meetings[i][1] <= days
//
// Runtime 44 ms      Beats 68.75%
// Memory  41.19 MB   Beats 18.75%
//
int countDays(int days, int** meetings, int meetingsSize, int* meetingsColSize) {
  int  Count;
  int  Index;
  int  PreIndex;
  
  //
  // Sort the meeting according to the start days first.
  // 1. Add the day from day to first start day.
  // 2. Check form second day pair. 
  //    <1>.If the previous end day is smaller than start day. Add the time gap to Count.
  //    <2>.If the previous end day is larger than start day. It is no gap value. Update the 
  //        end day if the previous end day is larger than end day.
  // 3. Add the day from last end day to last day.          
  //    
  qsort (meetings, meetingsSize, sizeof (int *), cmp);  
  Count = meetings[0][0] - 1;
  for (Index = 1; Index < meetingsSize; Index++) {             
    PreIndex = Index - 1;
    if (meetings[PreIndex][1] >= meetings[Index][0]) {
      if (meetings[PreIndex][1] > meetings[Index][1]) {
        meetings[Index][1] = meetings[PreIndex][1];
      }
    } else {      
      Count += meetings[Index][0] - meetings[PreIndex][1] - 1;
    }    
  }
  Count += days - meetings[meetingsSize - 1][1];
  return Count;
  //
  // mistake to consider 10^9 as 109 and use line sweep to do this. Get the runtime error if 
  // days is larger than 110.
  //
//  
//  int  Record[111] = {0};
//  int  Index;
//  int  Result;
//  
//  for (Index = 0; Index < meetingsSize; Index++) {
//    Record[meetings[Index][0]]++;
//    Record[meetings[Index][1] + 1]--;
//  }
//  Result = 0;
//  for (Index = 1; Index <= days; Index++) {
//    Record[Index] += Record[Index - 1];
//    if (Record[Index] == 0) {
//      Result++;
//    }
//  }
//  return Result;
}


int
main (
  void
  )
{
  int Number;
  int Cols;
  int Index;       
  int Logs1[3][2] = {{5,7},{1,3},{9,10}};
  int Logs2[2][2] = {{2,4},{1,3}};   
  int Logs3[1][2] = {{1,6}};                 
  
  int **Logs;


  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = countDays (10, (int **)Logs, 3, &Cols);
  if (Number == 2) {
    printf ("The nubmer of no meeting days are %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of pointers are %d and result is failed. The result should be 2.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = countDays (5, (int **)Logs, 2, &Cols);
  if (Number == 1) {
    printf ("The nubmer of no meeting days are %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of pointers are %d and result is failed. The result should be 1.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs3[Index], sizeof (int) * 2);
  }

  Cols = 2;
  Number = countDays (6, (int **)Logs, 1, &Cols);
  if (Number == 0) {
    printf ("The nubmer of no meeting days are %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of pointers are %d and result is failed. The result should be 0.\n", Number);
  }

}
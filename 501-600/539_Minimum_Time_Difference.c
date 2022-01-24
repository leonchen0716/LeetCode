#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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

#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given a list of 24-hour clock time points in "HH:MM" format, return the minimum
// minutes difference between any two time-points in the list.
//
// Runtime: 13 ms
// Memory Usage: 7.8 MB
//
int findMinDifference(char ** timePoints, int timePointsSize){
  int *Record;
  int  Hour;
  int  Min;
  int  Index;


  Record = malloc (timePointsSize * sizeof (int));
  for (Index = 0; Index < timePointsSize; Index++) {
    Hour = (timePoints[Index][0] - '0') * 10 +  timePoints[Index][1] - '0';
    Min  = (timePoints[Index][3] - '0') * 10 +  timePoints[Index][4] - '0';
    Record[Index] = Hour * 60 + Min;
  }

  qsort (Record, timePointsSize, sizeof (int), cmp);
  Min = INT_MAX;
  for (Index = 1; Index < timePointsSize; Index++) {
    if (Min > Record[Index] - Record[Index - 1]) {
      Min = Record[Index] - Record[Index - 1];
      if (Min == 0) {
        break;
      }
    }
  }

  if (Min > 24 * 60  + (Record[0] - Record[timePointsSize - 1])) {
    Min = 24 * 60  + (Record[0] - Record[timePointsSize - 1]);
  }

  free (Record);
  return Min;
}
#endif

//
// Given a list of 24-hour clock time points in "HH:MM" format, return the minimum
// minutes difference between any two time-points in the list.
// Runtime: 10 ms
// Memory Usage: 7.5 MB
//
int findMinDifference(char ** timePoints, int timePointsSize){
  int Record[1440] = {0};
  int  Hour;
  int  Min;
  int  Time;
  int  Index;
  int  FirstTime;
  int  PreTime;
  int  Res;

  //
  // Using bucket sort is better than quick sort soltion....
  //
  for (Index = 0; Index < timePointsSize; Index++) {
    Hour = (timePoints[Index][0] - '0') * 10 +  timePoints[Index][1] - '0';
    Min  = (timePoints[Index][3] - '0') * 10 +  timePoints[Index][4] - '0';
    Time = Hour * 60 + Min;
    if (Record[Time] != 0) {
      return 0;
    }
    Record[Time] = 1;
  }
  FirstTime = 0;
  for (Index = 0; Index < 1440; Index++) {
    if (Record[Index] == 1) {
      FirstTime = Index;
      break;
    }
  }
  Res = 1440;
  PreTime = FirstTime;
  for (Index = FirstTime + 1; Index < 1440; Index++) {
    if (Record[Index] == 1) {
      if (Res > Index - PreTime) {
        Res = Index - PreTime;
      }
      PreTime = Index;
    }
  }
  if (Res > 1440 + (FirstTime - PreTime)) {
    Res = 1440 + (FirstTime - PreTime);
  }

  return Res;
}

//
// Example 1:
//
// Input: timePoints = ["23:59","00:00"]
// Output: 1
// Example 2:
//
// Input: timePoints = ["00:00","23:59","00:00"]
// Output: 0
//
void
main (
  void
  )
{


  char *Timer1[2] = {"23:59","00:00"};
  char *Timer2[3] = {"00:00","23:59","00:00"};
  char *Timer3[3] = {"00:00","04:00","22:00"};

  printf ("findMinDifference is %d\n", findMinDifference (Timer1, 2));
  printf ("findMinDifference is %d\n", findMinDifference (Timer2, 3));
  printf ("findMinDifference is %d\n", findMinDifference (Timer3, 3)); // expect 120
}
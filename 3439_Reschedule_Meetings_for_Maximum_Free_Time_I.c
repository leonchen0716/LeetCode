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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

#if 0
//
// You are given an integer eventTime denoting the duration of an event, where the event occurs from
// time t = 0 to time t = eventTime.
//
// You are also given two integer arrays startTime and endTime, each of length n. These represent the
// start and end time of n non-overlapping meetings, where the ith meeting occurs during the
// time [startTime[i], endTime[i]].
//
// You can reschedule at most k meetings by moving their start time while maintaining the same duration,
// to maximize the longest continuous period of free time during the event.
//
// The relative order of all the meetings should stay the same and they should remain non-overlapping.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event.
//
// Constraints:
//
// 1 <= eventTime <= 10^9
// n == startTime.length == endTime.length
// 2 <= n <= 10^5
// 1 <= k <= n
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// Runtime  0     ms  Beats  100.00%
// Memory   19.59 MB  Beats  5.00%
//
int maxFreeTime(int eventTime, int k, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
   int End;
   int Start;
   int Cnt;
   int MaxFree;
   int CurrentFree;
   int TotalCnt;
   int *Record;
   int Index;

   //
   // Calulate how many free time slots first.
   //
   TotalCnt = startTimeSize - 1;
   if (startTime[0] != 0) {
     TotalCnt++;
   }
   if (endTime[endTimeSize - 1] != eventTime) {
     TotalCnt++;
   }
   //
   // Allocate memory and record all of these free time slots.
   //
   Record = malloc (TotalCnt * sizeof (int));
   Cnt = 0;
   if (startTime[0] != 0) {
     Record[Cnt++] = startTime[0];
   }
   for (Index = 0; Index < startTimeSize - 1; Index++) {
     Record[Cnt++] = startTime[Index + 1] - endTime[Index];
   }
   if (endTime[endTimeSize - 1] != eventTime) {
     Record[Cnt++] = eventTime - endTime[endTimeSize - 1];
   }
   //
   // Using sliding windows to calculate MaxFree values
   //
   MaxFree = 0;
   Start   = 0;
   for (End = 0; End < TotalCnt && End < k + 1; End++) {
     MaxFree += Record[End];
   }

   CurrentFree = MaxFree;
   while (End < TotalCnt) {
     CurrentFree -= Record[Start++];
     CurrentFree += Record[End++];
     if (CurrentFree > MaxFree) {
       MaxFree = CurrentFree;
     }
   }
   free (Record);
   return MaxFree;
}
#endif
//
// You are given an integer eventTime denoting the duration of an event, where the event occurs from
// time t = 0 to time t = eventTime.
//
// You are also given two integer arrays startTime and endTime, each of length n. These represent the
// start and end time of n non-overlapping meetings, where the ith meeting occurs during the
// time [startTime[i], endTime[i]].
//
// You can reschedule at most k meetings by moving their start time while maintaining the same duration,
// to maximize the longest continuous period of free time during the event.
//
// The relative order of all the meetings should stay the same and they should remain non-overlapping.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event.
//
// Constraints:
//
// 1 <= eventTime <= 10^9
// n == startTime.length == endTime.length
// 2 <= n <= 10^5
// 1 <= k <= n
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// Runtime  0      ms   Beats  100.00%
// Memory   17.66  MB   Beats  35.00%
//
int maxFreeTime(int eventTime, int k, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
  int End;
  int Start;
  int MaxFree;
  int CurrentFree;

  //
  // Enahnce code to not introduce new record buffer to store Gap.
  //
  CurrentFree = 0;
  MaxFree     = 0;
  for (End = 0; End < startTimeSize + 1; End++) {
    //
    // Using sliding windows to do this.
    // 1. If windows is larger than or equal k + 1, decreasing a right side gap.
    // 2. Always add a gap to left.
    // 3. Check the MaxFree in every iteration.
    //
    if (End >= k + 1) {
      if (End - k - 1 == 0) {
        CurrentFree -= startTime[End - k - 1];
      } else {
        CurrentFree -= (startTime[End - k - 1] - endTime[End - k - 2]);
      }
    }
    if (End == 0) {
      CurrentFree += startTime[End];
    } else if (End != startTimeSize) {
      CurrentFree += (startTime[End] - endTime[End - 1]);
    } else {
      CurrentFree += (eventTime - endTime[startTimeSize - 1]);
    }
    if (MaxFree < CurrentFree) {
      MaxFree = CurrentFree;
    }
  }
  return MaxFree;
}




int
main (
  void
  )
{
  int          StartTime1[] = {1,3};
  int          EndTime1[]   = {2,5};
  int          StartTime2[] = {0,2,9};
  int          EndTime2[]   = {1,4,10};
  int          StartTime3[] = {0,1,2,3,4};
  int          EndTime3[]   = {1,2,3,4,5};
  int          StartTime4[] = {7,21,25};
  int          EndTime4[]   = {13,25,78};
  int          Result;
  //
  //Example 1:
  //
  //Input: eventTime = 5, k = 1, startTime = [1,3], endTime = [2,5]
  //
  //Output: 2
  //
  //Explanation:
  //
  //
  //
  //Reschedule the meeting at [1, 2] to [2, 3], leaving no meetings during the time [0, 2].
  //
  //Example 2:
  //
  //Input: eventTime = 10, k = 1, startTime = [0,2,9], endTime = [1,4,10]
  //
  //Output: 6
  //
  //Explanation:
  //
  //
  //
  //Reschedule the meeting at [2, 4] to [1, 3], leaving no meetings during the time [3, 9].
  //
  //Example 3:
  //
  //Input: eventTime = 5, k = 2, startTime = [0,1,2,3,4], endTime = [1,2,3,4,5]
  //
  //Output: 0
  //
  //Explanation:
  //
  //There is no time during the event not occupied by meetings.
  //
  printf ("\n\n");

  Result = maxFreeTime (5, 1, StartTime1, sizeof (StartTime1) / sizeof (int), EndTime1, sizeof (EndTime1) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 2, Result);
  }

  Result = maxFreeTime (10, 1, StartTime2, sizeof (StartTime2) / sizeof (int), EndTime2, sizeof (EndTime2) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 6, Result);
  }

  Result = maxFreeTime (5, 2, StartTime3, sizeof (StartTime3) / sizeof (int), EndTime3, sizeof (EndTime3) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 0, Result);
  }

  Result = maxFreeTime (99, 1, StartTime4, sizeof (StartTime4) / sizeof (int), EndTime4, sizeof (EndTime4) / sizeof (int));
  if (Result ==21) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 21, Result);
  }

  return 0;
}
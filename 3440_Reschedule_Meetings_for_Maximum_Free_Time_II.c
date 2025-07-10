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
// You are given an integer eventTime denoting the duration of an event. You are also given two integer
// arrays startTime and endTime, each of length n.
//
// These represent the start and end times of n non-overlapping meetings that occur during the event between time t = 0
// and time t = eventTime, where the ith meeting occurs during the time [startTime[i], endTime[i]].
//
// You can reschedule at most one meeting by moving its start time while maintaining the same duration, such that the
// meetings remain non-overlapping, to maximize the longest continuous period of free time during the event.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event and they should remain non-overlapping.
//
// Note: In this version, it is valid for the relative ordering of the meetings to change after rescheduling one meeting.
//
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
//
// Constraints:
//
// 1 <= eventTime <= 109
// n == startTime.length == endTime.length
// 2 <= n <= 105
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// TLE at case 692
//
int maxFreeTime(int eventTime, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
  int  *Record;
  int  TotalCnt;
  int  Index;
  int  Offset;
  int  EventTime;
  int  CurrentFree;
  int  CombinedFree;
  bool CanCombine;
  int  MaxFree;

  //
  // Record all of the free time slot first.
  //
  TotalCnt = startTimeSize + 1;
  Record = malloc (TotalCnt * sizeof (int));
  Record[0] = startTime[0];
  for (Index = 1; Index < startTimeSize; Index++) {
    Record[Index] = startTime[Index] - endTime[Index - 1];

  }
  Record[startTimeSize] = eventTime - endTime[endTimeSize - 1];

  MaxFree = 0;
  for (Index = 0; Index < startTimeSize; Index++) {
    //
    // 1. Move the event to leff or right to create continuous free time frist.
    // 2. Try to move the time slot to previous free slot or next free slot to enlarge continuous free slot.
    // 3. Get the max current free time and then compare with Max free time.
    //
    CanCombine   = false;
    EventTime    = endTime[Index] - startTime[Index];
    CurrentFree  = Record[Index] + Record[Index + 1];
    CombinedFree = Record[Index] + Record[Index + 1] + EventTime;
    if (Index >= 1) {
      Offset = Index - 1;
      while (Offset >= 0 && Record[Offset] < EventTime) {
        Offset--;
      }
      if (Offset >= 0 && EventTime <= Record[Offset]) {
        CanCombine = true;
      }
    }
    if (!CanCombine && Index <= startTimeSize - 2) {
      Offset = Index + 2;
      while (Offset < TotalCnt && Record[Offset] < EventTime) {
        Offset++;
      }
//      printf ("Offset is %d Record[Offset] is %d\n", Offset, Record[Offset]);
      if (Offset < TotalCnt && EventTime <= Record[Offset]) {
//        printf ("Endalbe...\n");
        CanCombine = true;
      }
    }
    if (CanCombine) {
      CurrentFree = CombinedFree;
    }
//    printf ("The CurrentFree=%d and CombinedFree=%d\n", CurrentFree, CombinedFree);

    if (MaxFree < CurrentFree) {
      MaxFree = CurrentFree;
    }
  }

  return MaxFree;

}
#endif
#if 0
//
// You are given an integer eventTime denoting the duration of an event. You are also given two integer
// arrays startTime and endTime, each of length n.
//
// These represent the start and end times of n non-overlapping meetings that occur during the event between time t = 0
// and time t = eventTime, where the ith meeting occurs during the time [startTime[i], endTime[i]].
//
// You can reschedule at most one meeting by moving its start time while maintaining the same duration, such that the
// meetings remain non-overlapping, to maximize the longest continuous period of free time during the event.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event and they should remain non-overlapping.
//
// Note: In this version, it is valid for the relative ordering of the meetings to change after rescheduling one meeting.
//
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
//
// Constraints:
//
// 1 <= eventTime <= 109
// n == startTime.length == endTime.length
// 2 <= n <= 105
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// Runtime 8     ms   Beats   71.43%
// Memory  21.01 MB   Beats   0.00%
//
int maxFreeTime(int eventTime, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
  int  *Record;
  int  MaxIndex[3] = {-1, -1, -1};
  int  Max;
  int  TotalCnt;
  int  Index;
  int  Offset;
  int  EventTime;
  int  CurrentFree;
  int  MaxFree;
  int  MaxGap;

  //
  // Record all of the free time slot first.
  //
  TotalCnt = startTimeSize + 1;
  Record = malloc (TotalCnt * sizeof (int));
  Record[0] = startTime[0];
  for (Index = 1; Index < startTimeSize; Index++) {
    Record[Index] = startTime[Index] - endTime[Index - 1];

  }
  Record[startTimeSize] = eventTime - endTime[endTimeSize - 1];

  //
  // Get 3 most larger value Index
  //
  for (Offset = 0; Offset < 3; Offset++) {
    Max = -1;
    for (Index = 0; Index < TotalCnt; Index++) {
      if (MaxIndex[0] == Index || MaxIndex[1] == Index) {
        continue;
      }
      if (Max == -1 || Record[Max] < Record[Index]) {
        Max = Index;
      }
    }
    MaxIndex[Offset] = Max;
  }

  MaxFree = 0;
  for (Index = 0; Index < startTimeSize; Index++) {
    EventTime    = endTime[Index] - startTime[Index];
    CurrentFree  = Record[Index] + Record[Index + 1];
    //
    // Check if the time event can move to other free time gap.
    //
    if (Index != MaxIndex[0] && Index + 1 != MaxIndex[0]) {
      MaxGap = Record[MaxIndex[0]];
    } else if (Index != MaxIndex[1] && Index + 1 != MaxIndex[1]) {
      MaxGap = Record[MaxIndex[1]];
    } else {
      MaxGap = Record[MaxIndex[2]];
    }
    if (EventTime <= MaxGap) {
      CurrentFree += EventTime;
    }
    if (MaxFree < CurrentFree) {
      MaxFree = CurrentFree;
    }
  }

  return MaxFree;

}
#endif
#if 0
//
// You are given an integer eventTime denoting the duration of an event. You are also given two integer
// arrays startTime and endTime, each of length n.
//
// These represent the start and end times of n non-overlapping meetings that occur during the event between time t = 0
// and time t = eventTime, where the ith meeting occurs during the time [startTime[i], endTime[i]].
//
// You can reschedule at most one meeting by moving its start time while maintaining the same duration, such that the
// meetings remain non-overlapping, to maximize the longest continuous period of free time during the event.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event and they should remain non-overlapping.
//
// Note: In this version, it is valid for the relative ordering of the meetings to change after rescheduling one meeting.
//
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
//
// Constraints:
//
// 1 <= eventTime <= 109
// n == startTime.length == endTime.length
// 2 <= n <= 105
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// Runtime 7 ms      Beats 71.43%
// Memory  25.54 MB  Beats 0.00%
//
int maxFreeTime(int eventTime, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
  int  *Record;
  int  *RightMax;
  int  *LeftMax;
  int  TotalCnt;
  int  Index;
  int  EventTime;
  int  CurrentFree;
  int  MaxFree;
  int  MaxGap;

  //
  // Record all of the free time slot first and introduce LeftMax and RightMax to record the Left and LeftMax value.
  // it is better. But there are some solutions are quicker than this. How do they achive it.
  //
  TotalCnt = startTimeSize + 1;
  Record   = malloc (TotalCnt * sizeof (int));
  RightMax = malloc (TotalCnt * sizeof (int));
  LeftMax  = malloc (TotalCnt * sizeof (int));
  Record[0] = startTime[0];
  LeftMax[0] = startTime[0];
  for (Index = 1; Index < startTimeSize; Index++) {
    Record[Index] = startTime[Index] - endTime[Index - 1];
    LeftMax[Index] = Record[Index] > LeftMax[Index - 1] ? Record[Index] : LeftMax[Index - 1];
  }
  Record[startTimeSize] = eventTime - endTime[endTimeSize - 1];
  LeftMax[startTimeSize] = Record[startTimeSize] > LeftMax[startTimeSize - 1] ? Record[startTimeSize] : LeftMax[startTimeSize - 1];

  RightMax[startTimeSize] = Record[startTimeSize];
  for (Index = startTimeSize - 1; Index >= 0; Index--) {
    RightMax[Index] = RightMax[Index + 1] > Record[Index] ? RightMax[Index + 1] : Record[Index];
  }

  MaxFree = 0;
  for (Index = 0; Index < startTimeSize; Index++) {
    EventTime    = endTime[Index] - startTime[Index];
    CurrentFree  = Record[Index] + Record[Index + 1];
    MaxGap = 0;
    if (Index - 1 >= 0) {
      MaxGap = LeftMax[Index - 1];
    }
    if (Index + 2 <= startTimeSize) {
      if (MaxGap < RightMax[Index + 2]) {
        MaxGap = RightMax[Index + 2];
      }
    }
    if (EventTime <= MaxGap) {
      CurrentFree += EventTime;
    }
    if (MaxFree < CurrentFree) {
      MaxFree = CurrentFree;
    }
  }
  free (Record);
  free (RightMax);
  free (LeftMax);
  return MaxFree;

}
#endif
//
// You are given an integer eventTime denoting the duration of an event. You are also given two integer
// arrays startTime and endTime, each of length n.
//
// These represent the start and end times of n non-overlapping meetings that occur during the event between time t = 0
// and time t = eventTime, where the ith meeting occurs during the time [startTime[i], endTime[i]].
//
// You can reschedule at most one meeting by moving its start time while maintaining the same duration, such that the
// meetings remain non-overlapping, to maximize the longest continuous period of free time during the event.
//
// Return the maximum amount of free time possible after rearranging the meetings.
//
// Note that the meetings can not be rescheduled to a time outside the event and they should remain non-overlapping.
//
// Note: In this version, it is valid for the relative ordering of the meetings to change after rescheduling one meeting.
//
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
//
// Constraints:
//
// 1 <= eventTime <= 109
// n == startTime.length == endTime.length
// 2 <= n <= 105
// 0 <= startTime[i] < endTime[i] <= eventTime
// endTime[i] <= startTime[i + 1] where i lies in the range [0, n - 2].
//
// Runtime 4     ms  Beats 100.00%
// Memory  18.88 MB  Beats  71.43%
//
//
int maxFreeTime(int eventTime, int* startTime, int startTimeSize, int* endTime, int endTimeSize) {
  bool  *Record;
  int  MaxGap;
  int  Index;
  int  EventTime;
  int  CurrentFree;
  int  MaxFree;

  //
  // Instead of storing gap information. Enhance code to only store the information for the event time is movable in Record[].
  // If Movable, it can be two gaps + event time. if not, it is two gaps. And get max value in these.
  //
  Record = calloc (startTimeSize, sizeof(bool));
  MaxGap = startTime[0];
  for (Index = 1; Index < startTimeSize; Index++) {
    if (MaxGap >= endTime[Index] - startTime[Index]) {
      Record[Index] = true;
    }
    if (MaxGap < startTime[Index] - endTime[Index - 1]) {
      MaxGap = startTime[Index] - endTime[Index - 1];
    }
  }
  MaxGap = eventTime - endTime[endTimeSize - 1];
  for (Index = endTimeSize - 2; Index >= 0; Index--) {
    if (MaxGap >= endTime[Index] - startTime[Index]) {
      Record[Index] = true;
    }
    if (MaxGap < startTime[Index + 1] - endTime[Index]) {
      MaxGap = startTime[Index + 1] - endTime[Index];
    }
  }
  //
  // Get MaxFree.
  //
  MaxFree = 0;
  for (Index = 0; Index < startTimeSize; Index++) {
    EventTime    = endTime[Index] - startTime[Index];
    if (Index == 0) {
      CurrentFree = startTime[0] + startTime[1] - endTime[0];
    } else if (Index == startTimeSize - 1) {
      CurrentFree = eventTime - endTime[endTimeSize - 1] + startTime[endTimeSize - 1] - endTime[endTimeSize - 2];
    } else {
      CurrentFree = startTime[Index] - endTime[Index - 1] + startTime[Index + 1] - endTime[Index];
    }
    if (Record[Index]) {
      CurrentFree += EventTime;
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
  int          StartTime2[] = {0,7,9};
  int          EndTime2[]   = {1,8,10};
  int          StartTime3[] = {0,3,7,9};
  int          EndTime3[]   = {1,4,8,10};
  int          StartTime4[] = {0,1,2,3,4};
  int          EndTime4[]   = {1,2,3,4,5};
  int          StartTime5[] = {7,10,16};
  int          EndTime5[]   = {10,14,18};
  int          Result;
  //
  //Example 1:
  //
  //Input: eventTime = 5, startTime = [1,3], endTime = [2,5]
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
  //Input: eventTime = 10, startTime = [0,7,9], endTime = [1,8,10]
  //
  //Output: 7
  //
  //Explanation:
  //
  //
  //
  //Reschedule the meeting at [0, 1] to [8, 9], leaving no meetings during the time [0, 7].
  //
  //Example 3:
  //
  //Input: eventTime = 10, startTime = [0,3,7,9], endTime = [1,4,8,10]
  //
  //Output: 6
  //
  //Explanation:
  //
  //
  //
  //Reschedule the meeting at [3, 4] to [8, 9], leaving no meetings during the time [1, 7].
  //
  //Example 4:
  //
  //Input: eventTime = 5, startTime = [0,1,2,3,4], endTime = [1,2,3,4,5]
  //
  //Output: 0
  //
  //Explanation:
  //
  //There is no time during the event not occupied by meetings.
  //
  printf ("\n\n");

  Result = maxFreeTime (5, StartTime1, sizeof (StartTime1) / sizeof (int), EndTime1, sizeof (EndTime1) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 2, Result);
  }

  Result = maxFreeTime (10, StartTime2, sizeof (StartTime2) / sizeof (int), EndTime2, sizeof (EndTime2) / sizeof (int));
  if (Result == 7) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 7, Result);
  }

  Result = maxFreeTime (10, StartTime3, sizeof (StartTime3) / sizeof (int), EndTime3, sizeof (EndTime3) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 6, Result);
  }

  Result = maxFreeTime (5, StartTime4, sizeof (StartTime4) / sizeof (int), EndTime4, sizeof (EndTime4) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 0, Result);
  }

  Result = maxFreeTime (21, StartTime5, sizeof (StartTime5) / sizeof (int), EndTime5, sizeof (EndTime5) / sizeof (int));
  if (Result == 10) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 10, Result);
  }

  return 0;
}
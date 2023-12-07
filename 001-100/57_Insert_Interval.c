#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


#if 0
//
// 1. Handle NULL input special case.
// 2. Handle the insert to start or end case.
// 3. Using binary search to find which location to be assert.
//
// Handle caeses include:
// 1. No any overlap so insert new node directly.
// 2. Overlap cases
//    Both start and end overlap
//    Start Overlap but end no overlap
//    Start no overlap but End overlap
//
//
// combin if two elementa are overlapped.
//

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
// Output: [[1,2],[3,10],[12,16]]
// Explanation: Because the new interval [4,8] overlaps with [3,5],[6,7],[8,10].
//

//
// NOTE: Test result:
// Compare with using memcpy () and assign int. The memcpy version is 16 ms and assign int version is 12 ms. The memcpy isn't optimized to the copy speed.
// We can implement a optimized version.
//
int** insert(int** intervals, int intervalsSize, int* intervalsColSize, int* newInterval, int newIntervalSize, int* returnSize, int** returnColumnSizes){
  int Temp[2];
  int Index;
  int Start;
  int **Returnbuffer;
  int Left;
  int Right;
  int Mid;

  *returnColumnSizes = (int *)calloc (intervalsSize + 1, sizeof (int));
  Returnbuffer       = (int **)calloc (intervalsSize + 1, sizeof (int *));
  for (Index = 0; Index < intervalsSize + 1; Index++) {
    Returnbuffer[Index] = (int *)calloc (2, sizeof (int));
    (*returnColumnSizes)[Index] = 2;
  }
  *returnSize = 0;
  if (intervalsSize == 0) {
//   memcpy (Returnbuffer[(*returnSize)++], newInterval, sizeof (int) * 2);
   Returnbuffer[(*returnSize)][0] = newInterval[0];
   Returnbuffer[(*returnSize)][1] = newInterval[1];
   (*returnSize)++;
   return Returnbuffer;
  }
  //
  // Handle the newinterval is inserted to first item.
  //
  if (newInterval[0] <= intervals[0][1]) {
    //
    // New inserted item no overlap case. need added new item.
    //
    if (newInterval[1] < intervals[0][0]) {
//      memcpy (Returnbuffer[(*returnSize)++], newInterval, sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = newInterval[0];
      Returnbuffer[(*returnSize)][1] = newInterval[1];
      (*returnSize)++;
      Index = 0;
    } else {
      //
      // Inert new region.
      //
      for (Index = 0; Index < intervalsSize && newInterval[1] >= intervals[Index][1]; Index++);
      Returnbuffer[0][0] = newInterval[0] < intervals[0][0] ? newInterval[0] : intervals[0][0];
      //
      // check overlap or not. combine if overlap.
      //
      if (Index == intervalsSize || newInterval[1] >= intervals[Index][0]) {
        Returnbuffer[0][1] = Index == intervalsSize ? newInterval[1] : intervals[Index][1];
        Index++;
      } else {
        Returnbuffer[0][1] = newInterval[1];
      }
      (*returnSize)++;

    }
    for (Index = Index; Index < intervalsSize; Index++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Index], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Index][0];
      Returnbuffer[(*returnSize)][1] = intervals[Index][1];
      (*returnSize)++;
    }

    return Returnbuffer;
  }
  //
  // Handle the newinterval is inserted to last item.
  //
  if (newInterval[1] >= intervals[intervalsSize - 1][0]) {
    //
    // New inserted item no overlap case. need added new item.
    //
    if (newInterval[0] > intervals[intervalsSize - 1][1]) {
//      memcpy (Temp, newInterval, sizeof (int) * 2);
      Temp[0] = newInterval[0];
      Temp[1] = newInterval[1];
      Index = intervalsSize - 1;
    } else {
      for (Index = intervalsSize - 1; Index >= 0 && newInterval[0] <= intervals[Index][0]; Index--);
      //
      // check overlap or not. combine if overlap.
      //
      if (Index < 0  || newInterval[0] <= intervals[Index][1]) {
        Temp[0] = Index < 0 ? newInterval[0] : intervals[Index][0];
        Index--;
      } else {
        Temp[0] = newInterval[0];
      }
      Temp[1] = newInterval[1] > intervals[intervalsSize - 1][1] ? newInterval[1] : intervals[intervalsSize - 1][1];
    }
    for (Start = 0; Start <= Index; Start++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Start], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Start][0];
      Returnbuffer[(*returnSize)][1] = intervals[Start][1];
      (*returnSize)++;
    }
//    memcpy (Returnbuffer[(*returnSize)++], Temp, sizeof (int) * 2);
    Returnbuffer[(*returnSize)][0] = Temp[0];
    Returnbuffer[(*returnSize)][1] = Temp[1];
    (*returnSize)++;
    return Returnbuffer;
  }
  //
  // Using binary search to find location to be inserted.
  //
  Left = 0;
  Right = intervalsSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(intervals[Mid][0] <= newInterval[0]) {
      if (intervals[Mid][1] >= newInterval[0]) {
        break;
      }
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  //
  // Not found so intert New item directly.
  //
  if (Left > Right) {
    for (Index = 0; Index <= Right; Index++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Index], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Index][0];
      Returnbuffer[(*returnSize)][1] = intervals[Index][1];
      (*returnSize)++;
    }
    if (newInterval[1] >=  intervals [Left][0]) {
      for (Index = Left; Index < intervalsSize && newInterval[1] >= intervals[Index][1]; Index++);
      Returnbuffer[(*returnSize)][0] = newInterval[0];
      if (Index == intervalsSize || newInterval[1] >= intervals[Index][0]) {
        Returnbuffer[(*returnSize)][1] = Index == intervalsSize ? newInterval[1] : intervals[Index][1];
        Index++;
      } else {
        Returnbuffer[(*returnSize)][1] = newInterval[1];
      }
      (*returnSize)++;
      Left = Index;
    } else {
//      memcpy (Returnbuffer[(*returnSize)++], newInterval, sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = newInterval[0];
      Returnbuffer[(*returnSize)][1] = newInterval[1];
      (*returnSize)++;
    }
    for (Index = Left; Index < intervalsSize; Index++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Index], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Index][0];
      Returnbuffer[(*returnSize)][1] = intervals[Index][1];
      (*returnSize)++;
    }
  } else {
    //
    // copy left part
    //
    for (Index = 0; Index < Mid; Index++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Index], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Index][0];
      Returnbuffer[(*returnSize)][1] = intervals[Index][1];
      (*returnSize)++;
    }
    //
    // combine overlap part to one.
    //
    for (Index = Mid; Index < intervalsSize && newInterval[1] >= intervals[Index][1]; Index++);
    Returnbuffer[(*returnSize)][0] = intervals[Mid][0];
    if (Index == intervalsSize || newInterval[1] >= intervals[Index][0]) {
      Returnbuffer[(*returnSize)][1] = Index == intervalsSize ? newInterval[1] : intervals[Index][1];
      Index++;
    } else {
      Returnbuffer[(*returnSize)][1] = newInterval[1];
    }
    (*returnSize)++;
    //
    // Handle other part.
    //
    for (Index = Index; Index < intervalsSize; Index++) {
//      memcpy (Returnbuffer[(*returnSize)++], intervals[Index], sizeof (int) * 2);
      Returnbuffer[(*returnSize)][0] = intervals[Index][0];
      Returnbuffer[(*returnSize)][1] = intervals[Index][1];
      (*returnSize)++;
    }
  }
  return Returnbuffer;
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
// Output: [[1,2],[3,10],[12,16]]
// Explanation: Because the new interval [4,8] overlaps with [3,5],[6,7],[8,10].
//
//
// Runtime
// Details
// 18ms
// Beats 20.00%of users with C
// Memory
// Details
// 9.33MB
// Beats 16.25%of users with C
//
int** insert(int** intervals, int intervalsSize, int* intervalsColSize, int* newInterval, int newIntervalSize, int* returnSize, int** returnColumnSizes){
  int Index;
  int **Returnbuffer;
  int Result;

  *returnColumnSizes = (int *)calloc (intervalsSize + 1, sizeof (int));
  Returnbuffer       = (int **)calloc (intervalsSize + 1, sizeof (int *));
  for (Index = 0; Index < intervalsSize + 1; Index++) {
    Returnbuffer[Index] = (int *)calloc (2, sizeof (int));
    (*returnColumnSizes)[Index] = 2;
  }

  Result = 0;
  //
  // 3 steps:
  // 1. Put all of the intervals before new interval to buffer directly.
  // 2. Insert new interval and merge these intervals if overlapped.
  // 3. Put all of the intervals after new interval to buffer directly.
  //

  //
  // Step 1: Put all of the intervals before new interval to buffer directly.
  //
  for (Index = 0; Index < intervalsSize && intervals[Index][1] < newInterval[0]; Index++, Result++) {
    Returnbuffer[Result][0] = intervals[Index][0];
    Returnbuffer[Result][1] = intervals[Index][1];
  }

  //
  // Step 2. Insert new interval and merge these intervals if overlapped.
  //
  for ( ;Index < intervalsSize && intervals[Index][0] <= newInterval[1]; Index++ ) {
    newInterval[0] = MIN (newInterval[0], intervals[Index][0]);
    newInterval[1] = MAX (newInterval[1], intervals[Index][1]);
  }
  Returnbuffer[Result][0] = newInterval[0];
  Returnbuffer[Result][1] = newInterval[1];
  Result++;

  //
  // Step 3. Put all of the intervals after new interval to buffer directly.
  //
  for (; Index < intervalsSize; Index++, Result++) {
    Returnbuffer[Result][0] = intervals[Index][0];
    Returnbuffer[Result][1] = intervals[Index][1];
  }
  *returnSize = Result;
  return Returnbuffer;
}

main (
  void
  )
{

  int  Index;
  int  Col;
  int  StrCount;
  int  ReturnSize;
  int  *ReturnColumnSizes;
  int  **ReturnBuffer;
  int  ArrayTemp[6][2] = {{-1,0},{3,5},{6,7},{8,10}, {16,19}, {23, 29}};
  int  ArrayTemp1[3][2] = {{1,4},{9,12},{19,22}};
  int  **Array;

  int  NewInsert[2] = {10, 15};
  int  Item1[1][2] = {{1, 5}};
  int  NewInsert1[2] = {2, 7};
  int  NewInsert2[2] = {7, 13};

  Array = (int **)malloc (6* sizeof (int *));
  for (Index = 0; Index < 6; Index++) {
    Array[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array[Index], ArrayTemp[Index], sizeof (int) * 2);
  }

  printf ("\nprint the array before insert......\n");

  for (Index = 0; Index < 6; Index++) {
    printf (" [");
    for (Col = 0; Col < 2; Col++) {
      printf ("%4d", Array[Index][Col]);
      if (Col != 1) {
        printf (", ");
      }
    }
    printf ("] ");
  }

   ReturnSize = 0;
   ReturnBuffer = insert(Array, 6, NULL, NewInsert, 2, &ReturnSize, &ReturnColumnSizes);
   printf ("\nThe ReturnSize is %d\n", ReturnSize);
   for (Index = 0; Index < ReturnSize; Index++) {
     printf (" [");
     for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
       printf ("%4d", ReturnBuffer[Index][Col]);
       if (Col != 1) {
         printf (", ");
       }
     }
     printf ("] ");
   }

   ReturnSize = 0;
   ReturnBuffer = insert(NULL, 0, NULL, NewInsert, 2, &ReturnSize, &ReturnColumnSizes);
   printf ("\nThe ReturnSize is %d\n", ReturnSize);
   for (Index = 0; Index < ReturnSize; Index++) {
     printf (" [");
     for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
       printf ("%4d", ReturnBuffer[Index][Col]);
       if (Col != 1) {
         printf (", ");
       }
     }
     printf ("] ");
   }


  Array = (int **)malloc (1* sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Array[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array[Index], Item1[Index], sizeof (int) * 2);
  }

  printf ("\nprint the array before insert......\n");

  for (Index = 0; Index < 1; Index++) {
    printf (" [");
    for (Col = 0; Col < 2; Col++) {
      printf ("%4d", Array[Index][Col]);
      if (Col != 1) {
        printf (", ");
      }
    }
    printf ("] ");
  }

   ReturnSize = 0;
   ReturnBuffer = insert(Array, 1, NULL, NewInsert1, 2, &ReturnSize, &ReturnColumnSizes);
   printf ("\nThe ReturnSize is %d\n", ReturnSize);
   for (Index = 0; Index < ReturnSize; Index++) {
     printf (" [");
     for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
       printf ("%4d", ReturnBuffer[Index][Col]);
       if (Col != 1) {
         printf (", ");
       }
     }
     printf ("] ");
   }

  Array = (int **)malloc (3* sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Array[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array[Index], ArrayTemp1[Index], sizeof (int) * 2);
  }

  printf ("\nprint the array before insert......\n");

  for (Index = 0; Index < 3; Index++) {
    printf (" [");
    for (Col = 0; Col < 2; Col++) {
      printf ("%4d", Array[Index][Col]);
      if (Col != 1) {
        printf (", ");
      }
    }
    printf ("] ");
  }

   ReturnSize = 0;
   ReturnBuffer = insert(Array, 3, NULL, NewInsert2, 2, &ReturnSize, &ReturnColumnSizes);
   printf ("\nThe ReturnSize is %d\n", ReturnSize);
   for (Index = 0; Index < ReturnSize; Index++) {
     printf (" [");
     for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
       printf ("%4d", ReturnBuffer[Index][Col]);
       if (Col != 1) {
         printf (", ");
       }
     }
     printf ("] ");
   }

}
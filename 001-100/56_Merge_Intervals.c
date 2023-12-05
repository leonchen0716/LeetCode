#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#if 0
int cmp(const int **a, const int **b)
{
 return (*a)[0] -(*b)[0];
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
// Input: intervals = [[1,3],[2,6],[8,10],[15,18]]
// Output: [[1,6],[8,10],[15,18]]
// Explanation: Since intervals [1,3] and [2,6] overlaps, merge them into [1,6].
//
// Input: intervals = [[1,4],[4,5]]
// Output: [[1,5]]
// Explanation: Intervals [1,4] and [4,5] are considered overlapping.
int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes){

  int **Returnbuffer;
  int OverlapCount;
  int Index;
  int MaxValue;

  qsort(intervals, intervalsSize, sizeof(int *), cmp);
  *returnSize = 0;
  *returnColumnSizes = (int *)calloc (intervalsSize, sizeof (int));
  Returnbuffer       = (int **)calloc (intervalsSize, sizeof (int *));

  OverlapCount = 1;
  MaxValue = intervals[0][1];
  for (Index = 1; Index < intervalsSize; Index++) {
    //
    // overlap if previous end is large than or equal to start of current.
    //
    if (MaxValue >= intervals[Index][0]) {
      //
      // Record the max value to handle a region is a sub region of other region.
      // ex: [1, 4] and [2, 3]. [2,3 is a sub region of [1, 4]
      //
      if (MaxValue < intervals[Index][1]) {
        MaxValue = intervals[Index][1];
      }
      OverlapCount++;
    } else {
      Returnbuffer[*returnSize] = (int *)calloc (2, sizeof (int));
      Returnbuffer[*returnSize][0] = intervals[Index - OverlapCount][0];
      Returnbuffer[*returnSize][1] = MaxValue;
      (*returnColumnSizes)[*returnSize] = 2;
      (*returnSize)++;
      OverlapCount = 1;
      MaxValue = intervals[Index][1];
    }
  }
  //
  // since we from 1 to handle previous case, we need handle last case
  // here.
  //
  Returnbuffer[*returnSize] = (int *)calloc (2, sizeof (int));
  Returnbuffer[*returnSize][0] = intervals[Index - OverlapCount][0];
  Returnbuffer[*returnSize][1] = MaxValue;
  (*returnColumnSizes)[*returnSize] = 2;
  (*returnSize)++;

  return Returnbuffer;
}
#endif

int cmp(const int **a, const int **b)
{
 return (*a)[0] -(*b)[0];
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
// Input: intervals = [[1,3],[2,6],[8,10],[15,18]]
// Output: [[1,6],[8,10],[15,18]]
// Explanation: Since intervals [1,3] and [2,6] overlaps, merge them into [1,6].
//
// Input: intervals = [[1,4],[4,5]]
// Output: [[1,5]]
// Explanation: Intervals [1,4] and [4,5] are considered overlapping.
int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes){

  int **Returnbuffer;
  int Start;
  int Index;
  int MaxValue;

  qsort(intervals, intervalsSize, sizeof(int *), cmp);
  *returnSize = 0;
  *returnColumnSizes = (int *)calloc (intervalsSize, sizeof (int));
  Returnbuffer       = (int **)calloc (intervalsSize, sizeof (int *));

  Start = 0;
  MaxValue = intervals[Start][1];
  for (Index = 1; Index < intervalsSize; Index++) {
    //
    // overlap if previous end is large than or equal to start of current.
    //
    if (MaxValue >= intervals[Index][0]) {
      //
      // Record the max value to handle a region is a sub region of other region.
      // ex: [1, 4] and [2, 3]. [2,3 is a sub region of [1, 4]
      //
      if (MaxValue < intervals[Index][1]) {
        MaxValue = intervals[Index][1];
      }
    } else {
      Returnbuffer[*returnSize] = (int *)calloc (2, sizeof (int));
      Returnbuffer[*returnSize][0] = intervals[Start][0];
      Returnbuffer[*returnSize][1] = MaxValue;
      (*returnColumnSizes)[*returnSize] = 2;
      (*returnSize)++;
      Start = Index;
      MaxValue = intervals[Start][1];
    }
  }
  //
  // since we from 1 to handle previous case, we need handle last case
  // here.
  //
  Returnbuffer[*returnSize] = (int *)calloc (2, sizeof (int));
  Returnbuffer[*returnSize][0] = intervals[Start][0];
  Returnbuffer[*returnSize][1] = MaxValue;
  (*returnColumnSizes)[*returnSize] = 2;
  (*returnSize)++;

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
  int  ArrayTemp[4][2] = {{1,3},{2,6},{8,10}, {15,18}};
  int **Array;

  int  Array2Temp[2][2] = {{1,4},{4,5}};
  int **Array2;
  int  Array3Temp[2][2] = {{1,4},{2, 3}};
  int **Array3;

  Array = (int **)malloc (4* sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Array[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array[Index], ArrayTemp[Index], sizeof (int) * 2);
  }
   ReturnSize = 0;
   ReturnBuffer = merge(Array, 4, NULL, &ReturnSize, &ReturnColumnSizes);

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

  Array2 = (int **)malloc (2* sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Array2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array2[Index], Array2Temp[Index], sizeof (int) * 2);
  }
   ReturnSize = 0;
   ReturnBuffer = merge(Array2, 2, NULL, &ReturnSize, &ReturnColumnSizes);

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

  Array3 = (int **)malloc (2* sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Array3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Array3[Index], Array3Temp[Index], sizeof (int) * 2);
  }
   ReturnSize = 0;
   ReturnBuffer = merge(Array3, 2, NULL, &ReturnSize, &ReturnColumnSizes);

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

//  printf ("\nprint the array before sort......\n");
//
//  for (Index = 0; Index < 5; Index++) {
//    printf (" [");
//    for (Col = 0; Col < 2; Col++) {
//      printf ("%4d", Array[Index][Col]);
//      if (Col != 1) {
//        printf (", ");
//      }
//    }
//    printf ("] ");
//  }
//  qsort(Array, 5, sizeof(int *), cmp);
//
//  printf ("\nprint the array after sort......\n");
//
//  for (Index = 0; Index < 5; Index++) {
//    printf (" [");
//    for (Col = 0; Col < 2; Col++) {
//      printf ("%4d", Array[Index][Col]);
//      if (Col != 1) {
//        printf (", ");
//      }
//    }
//    printf ("] ");
//  }
}
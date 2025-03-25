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

int cmp2(const void *a, const void *b)
{
 return (*(int **)a)[1] - (*(int **)b)[1];
}

// 
// You are given an integer n representing the dimensions of an n x n grid, with the origin at the bottom-left 
// corner of the grid. You are also given a 2D array of coordinates rectangles, where rectangles[i] is in the 
// form [startx, starty, endx, endy], representing a rectangle on the grid. Each rectangle is defined as follows:
// 
// (startx, starty): The bottom-left corner of the rectangle.
// (endx, endy): The top-right corner of the rectangle.
// Note that the rectangles do not overlap. Your task is to determine if it is possible to make either two 
//   horizontal or two vertical cuts on the grid such that:
// 
// Each of the three resulting sections formed by the cuts contains at least one rectangle.
// Every rectangle belongs to exactly one section.
// Return true if such cuts can be made; otherwise, return false.
// 
// Constraints:
// 
// 3 <= n <= 10^9
// 3 <= rectangles.length <= 105
// 0 <= rectangles[i][0] < rectangles[i][2] <= n
// 0 <= rectangles[i][1] < rectangles[i][3] <= n
// No two rectangles overlap.
//   
bool checkValidCuts(int n, int** rectangles, int rectanglesSize, int* rectanglesColSize) {    
  int  Count;
  int  Index;
  int  Found;
  
 
  //
  // Sort by X form low to high so we can check vertical line first.
  //
  qsort (rectangles, rectanglesSize, sizeof (int *), cmp);  
  Count = 0;
  Found = -1;
  for (Index = 1; Index < rectanglesSize; Index++) {             
    if (rectangles[Index][0] == rectangles[Index - 1][2] && Found != rectangles[Index][0]) {
      if (Count == 1) {
        return true;
      }
      Count++;
      Found = rectangles[Index][0];
    } else if (rectangles[Index][2] < rectangles[Index - 1][2]) {
      rectangles[Index][2] = rectangles[Index - 1][2];
    }
  }
  
  //
  // Sort by Y form low to high so we can check horizontal line.
  //
  qsort (rectangles, rectanglesSize, sizeof (int *), cmp2);  
  Count = 0;
  Found = -1;
  for (Index = 1; Index < rectanglesSize; Index++) {             
    if (rectangles[Index][1] == rectangles[Index - 1][3] && Found != rectangles[Index][1]) {
      if (Count == 1) {
        return true;
      }
      Count++;
      Found = rectangles[Index][1];
    } else if (rectangles[Index][3] < rectangles[Index - 1][3]) {
      rectangles[Index][3] = rectangles[Index - 1][3];
    }
  }
  return false;
  
}


int
main (
  void
  )
{
  bool Result;
  int  Cols;
  int Index;
  int Logs1[4][4] = {{1,0,5,2},{0,2,2,4}, {3,2,5,3}, {0,4,4,5}};
  int Logs2[4][4] = {{0,0,1,1},{2,0,3,4}, {0,2,2,3}, {3,0,4,3}};
  int Logs3[5][4] = {{0,2,2,4},{1,0,3,2}, {2,2,3,4}, {3,0,4,2}, {3,2,4,4}};  
  
  int **Logs;


  printf ("\n\n");

  Logs = malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Logs[Index] = malloc (4 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 4);
  }
  Cols = 4;
  Result = checkValidCuts (5, (int **)Logs, 4, &Cols);
  if (Result) {
    printf ("It can valid cut to two parts and result is passed.\n");
  } else {
    printf ("It can valid cut to two parts but it show cannot. The result is failed.\n");
  }

  printf ("\n\n");

  Logs = malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Logs[Index] = malloc (4 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 4);
  }
  Cols = 4;
  Result = checkValidCuts (4, (int **)Logs, 4, &Cols);
  if (Result) {
    printf ("It can valid cut to two parts and result is passed.\n");
  } else {
    printf ("It can valid cut to two parts but it show cannot. The result is failed.\n");
  }
  
  printf ("\n\n");

  Logs = malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Logs[Index] = malloc (4 * sizeof (int));
    memcpy (Logs[Index], Logs3[Index], sizeof (int) * 4);
  }
  Cols = 4;
  Result = checkValidCuts (4, (int **)Logs, 5, &Cols);
  if (!Result) {
    printf ("It cannot valid cut to two parts and result is passed.\n");
  } else {
    printf ("It cannot valid cut to two parts but it show can. The result is failed.\n");
  }  
  
  return 0;
}
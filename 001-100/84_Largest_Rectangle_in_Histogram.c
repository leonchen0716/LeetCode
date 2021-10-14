#include <stdio.h>
#include <stdbool.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

//int largestRectangleArea(int* heights, int heightsSize){
//
//  int MaxArea;
//  int Right;
//  int Left;
//  int Index;
//
//
//  //
//  // Uisng brute force to resolve this.
//  // The idea is to use the height of every bar to get the max area,
//  // And then choose the finaly max area from these max areas in every bar.
//  // NOTE: The algorithm is O(n^2). it will exceed time limit so we need think other
//  // method.
//  //
//  MaxArea = 0;
//  for (Index = 0; Index < heightsSize; Index++) {
//
//    for (Left = Index - 1; Left >= 0 && heights[Left] >= heights[Index]; Left--);
//    for (Right = Index + 1; Right <= heightsSize - 1 && heights[Right] >= heights[Index]; Right++);
//    MaxArea = MAX (MaxArea, heights[Index] * (Right - Left - 1));
//  }
//
//  return MaxArea;
//}

//
//Given an array of integers heights representing the histogram's
//bar height where the width of each bar is 1, return the area of
//the largest rectangle in the histogram.
//
//Input: heights = [2,1,5,6,2,3]
//Output: 10
//Explanation: The above is a histogram where width of each bar is 1.
//The largest rectangle is shown in the red area, which has an area = 10 units.
//
int largestRectangleArea(int* heights, int heightsSize){

  int MaxArea;
  int *Stack;
  int Top;
  int Right;
  int Height;


  Stack = (int *)calloc (heightsSize, sizeof (int));
  Top = 0;
  MaxArea = 0;
  Right   = 0;
  //
  // 1. Push the index to stack if stack is empty or the height is larger than the height of top inexe.
  // 2. Once find the height is smaller than height of top index, return to calculate the area size until
  //    height is larger than the height of top inexe.
  // 3. Finally, calculate the remaining stack value.
  //
  while (true) {
    if (Right < heightsSize  && (Top == 0  || heights[Right] >= heights[Stack[Top - 1]])) {
      Stack[Top++] = Right;
      Right++;
    } else if (Top != 0) {
      Height = heights[Stack[--Top]];
//      printf ("The Height is %d\n", Height);
      MaxArea = MAX (MaxArea, Height * (Top == 0 ? Right : Right - Stack[Top - 1] - 1));
//      printf ("The MaxAread is %d\n", MaxArea);
    } else {
      break;
    }
  }
  free (Stack);
  return MaxArea;
}

main (
  void
  )
{
  int height1[] = {2,1,5,6,2,3};
  int height2[] = {2,4};
  int height3[] = {3};
//  int height4[] = {1,2,1};

  printf ("The value is %d\n", largestRectangleArea (height1, sizeof (height1) / sizeof (int)));
  printf ("The value is %d\n", largestRectangleArea (height2, sizeof (height2) / sizeof (int)));
  printf ("The value is %d\n", largestRectangleArea (height3, sizeof (height3) / sizeof (int)));
}
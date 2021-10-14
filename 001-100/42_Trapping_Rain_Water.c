#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
//  Array :[0,1,0,2,1,0,1,3,2,1,2,1] Result : 6
//  1 + 1 + 2 + 1 + 1 = 6
//  using two pointer method to do this.
//  Can find the function description at
// https://leetcode.com/problems/trapping-rain-water/
//
int trap(int* height, int heightSize){
  int   LeftMax;
  int   RightMax;
  int   MinLeftRightMax;
  int   Left;
  int   Right;
  int   Water;

  if (height == NULL || heightSize < 3) {
    return 0;
  }

  Left = 0;
  Right = heightSize - 1;
  LeftMax = 0;
  RightMax = 0;
  MinLeftRightMax = 0;
  Water = 0;
  while (Left < Right) {
    LeftMax  = MAX (LeftMax, height[Left]);
    RightMax = MAX (RightMax, height[Right]);
    MinLeftRightMax = MIN (LeftMax, RightMax);
    if (height[Left] < height[Right]) {
      Water += (MinLeftRightMax - height[Left]);
      Left++;
    } else {
      Water += (MinLeftRightMax - height[Right]);
      Right--;
    }
  }
  return Water;
}
main (
  void
  )
{
  int nums[] = {0,1,0,2,1,0,1,3,2,1,2,1};

  //
  //  Array :[0,1,0,2,1,0,1,3,2,1,2,1] Result : 6
  //
  printf ("The water is %d  \n", trap (nums, 12));
}
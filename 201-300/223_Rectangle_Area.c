#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
int GetLen (int ax1, int ax2, int bx1, int bx2) {

  //
  // Four cases:
  // 1. b in a
  // 2. b1 in a, b2 not in a
  // 3. b2 in a, b1 not in a
  // 4. b and a does't overlap.
  //
  if ((bx1 >= ax1 && bx1 <= ax2) && (bx2 >= ax1 && bx2 <= ax2)) {
    return bx2 - bx1;
  } else if (bx1 >= ax1 && bx1 <= ax2) {
    return ax2 - bx1;
  } else if (bx2 >= ax1 && bx2 <= ax2) {
    return bx2 - ax1;
  }
  return 0;
}

//
// Given the coordinates of two rectilinear rectangles in a 2D plane, return
// the total area covered by the two rectangles.
//
// The first rectangle is defined by its bottom-left corner (ax1, ay1) and
// its top-right corner (ax2, ay2).
//
// The second rectangle is defined by its bottom-left corner (bx1, by1) and
// its top-right corner (bx2, by2).
//
// Input: ax1 = -3, ay1 = 0, ax2 = 3, ay2 = 4, bx1 = 0, by1 = -1, bx2 = 9, by2 = 2
// Output: 45
//
// Input: ax1 = -2, ay1 = -2, ax2 = 2, ay2 = 2, bx1 = -2, by1 = -2, bx2 = 2, by2 = 2
// Output: 16
//
// Runtime: 4 ms
// Memory Usage: 5.8 MB
//
int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2){
//#if 0
//  int   aXLen;
//  int   aYLen;
//  int   bXLen;
//  int   bYLen;
//  int   x1;
//  int   x2;
//  int   y1;
//  int   y2;
//  int   XLen;
//  int   YLen;
//
//  aXLen = ax2 - ax1;
//  aYLen = ay2 - ay1;
//  bXLen = bx2 - bx1;
//  bYLen = by2 - by1;
//
//  if (aXLen >= bXLen) {
//    if ((bx1 >= ax1 && bx1 <= ax2) && (bx2 >= ax1 && bx2 <= ax2)) {
//      x1 = bx1;
//      x2 = bx2;
//    } else if (bx1 >= ax1 && bx1 <= ax2) {
//      x1 = bx1;
//      x2 = ax2;
//    } else if (bx2 >= ax1 && bx2 <= ax2) {
//      x1 = ax1;
//      x2 = bx2;
//    } else {
//      x1 = 0;
//      x2 = 0;
//    }
//  } else {
//    if ((ax1 >= bx1 && ax1 <= bx2) && (ax2 >= bx1 && ax2 <= bx2)) {
//      x1 = ax1;
//      x2 = ax2;
//    } else if (ax1 >= bx1 && ax1 <= bx2) {
//      x1 = ax1;
//      x2 = bx2;
//    } else if (ax2 >= bx1 && ax2 <= bx2) {
//      x1 = bx1;
//      x2 = ax2;
//    } else {
//      x1 = 0;
//      x2 = 0;
//    }
//  }
//  if (aYLen >= bYLen) {
//    if ((by1 >= ay1 && by1 <= ay2) && (by2 >= ay1 && by2 <= ay2)) {
//      y1 = by1;
//      y2 = by2;
//    } else if (by1 >= ay1 && by1 <= ay2) {
//      y1 = by1;
//      y2 = ay2;
//    } else if (by2 >= ay1 && by2 <= ay2) {
//      y1 = ay1;
//      y2 = by2;
//    } else {
//      x1 = 0;
//      x2 = 0;
//    }
//  } else {
//    if ((ay1 >= by1 && ay1 <= by2) && (ay2 >= by1 && ay2 <= by2)) {
//      y1 = ay1;
//      y2 = ay2;
//    } else if (ay1 >= by1 && ay1 <= by2) {
//      y1 = ay1;
//      y2 = by2;
//    } else if (ay2 >= by1 && ay2 <= by2) {
//      y1 = by1;
//      y2 = ay2;
//    } else {
//      x1 = 0;
//      x2 = 0;
//    }
//  }
//
//  return (ay2 - ay1) * (ax2 - ax1) + (by2 - by1) * (bx2 - bx1) - (y2 - y1) * (x2 - x1);
//#endif
// Runtime: 4 ms
// Memory Usage: 5.7 MB
  int TotalArea;
  int   aXLen;
  int   aYLen;
  int   bXLen;
  int   bYLen;
  int   XLen;
  int   YLen;

  //
  // calculate the two area size and sub overlap part.
  //
  TotalArea = (ay2 - ay1) * (ax2 - ax1) + (by2 - by1) * (bx2 - bx1);
  aXLen = ax2 - ax1;
  aYLen = ay2 - ay1;
  bXLen = bx2 - bx1;
  bYLen = by2 - by1;

  if (aXLen >= bXLen) {
    XLen = GetLen (ax1, ax2, bx1, bx2);
  } else {
    XLen = GetLen (bx1, bx2, ax1, ax2);
  }
  if (aYLen >= bYLen) {
    YLen = GetLen (ay1, ay2, by1, by2);
  } else {
    YLen = GetLen (by1, by2, ay1, ay2);
  }
  return TotalArea - XLen * YLen;
}
#endif


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2){
  int  AreaA;
  int  AreaB;
  int  OverlapArea;
  int  OverlapHight;
  int  OverlapWidth;

  AreaA = (ax2 - ax1) * (ay2 - ay1);
  AreaB = (bx2 - bx1) * (by2 - by1);
  OverlapWidth = MIN (ax2, bx2) - MAX (ax1, bx1);
  OverlapHight = MIN (ay2, by2) - MAX (ay1, by1);
  OverlapArea = 0;
  if (OverlapWidth > 0 && OverlapHight > 0) {
    OverlapArea = OverlapWidth * OverlapHight;
  }
  return AreaA + AreaB - OverlapArea;

}


int
main (
  void
  )
{
  struct TreeNode  *Head;

// Input: ax1 = -3, ay1 = 0, ax2 = 3, ay2 = 4, bx1 = 0, by1 = -1, bx2 = 9, by2 = 2
// Output: 45
//
// Input: ax1 = -2, ay1 = -2, ax2 = 2, ay2 = 2, bx1 = -2, by1 = -2, bx2 = 2, by2 = 2
// Output: 16
  printf ("The area is %d\n", computeArea (-3, 0, 3, 4, 0, -1, 9, 2));
  printf ("The area is %d\n", computeArea (-2, -2, 2, 2, -2, -2, 2, 2));

}




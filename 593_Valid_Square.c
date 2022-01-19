#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

bool IsIsoscelesRightTriangle (int *P1, int *P2, int *P3) {
  int A;
  int B;
  int C;


  A = ((P1[0] - P2[0]) * (P1[0] - P2[0])) + ((P1[1] - P2[1]) * (P1[1] - P2[1]));
  B = ((P1[0] - P3[0]) * (P1[0] - P3[0])) + ((P1[1] - P3[1]) * (P1[1] - P3[1]));
  C = ((P2[0] - P3[0]) * (P2[0] - P3[0])) + ((P2[1] - P3[1]) * (P2[1] - P3[1]));
  return (A > B && A > C && A == B + C && B == C) ||
         (B > A && B > C && B == A + C && A == C) ||
         (C > A && C > B && C == A + B && A == B);
}

//
// Given the coordinates of four points in 2D space p1, p2, p3 and p4, return true if the four points construct a square.
// The coordinate of a point pi is represented as [xi, yi]. The input is not given in any order.
// A valid square has four equal sides with positive length and four equal angles (90-degree angles).
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
bool validSquare(int* p1, int p1Size, int* p2, int p2Size, int* p3, int p3Size, int* p4, int p4Size){

  return IsIsoscelesRightTriangle (p1, p2, p3) && IsIsoscelesRightTriangle (p1, p2, p4) && IsIsoscelesRightTriangle (p2, p3, p4);
}

//
// Example 1:
// Input: p1 = [0,0], p2 = [1,1], p3 = [1,0], p4 = [0,1]
// Output: true
//
// Example 2:
// Input: p1 = [0,0], p2 = [1,1], p3 = [1,0], p4 = [0,12]
// Output: false
//
// Example 3:
// Input: p1 = [1,0], p2 = [-1,0], p3 = [0,1], p4 = [0,-1]
// Output: true
//
void
main (
  void
  )
{
  int P11[2] = {0,0};
  int P12[2] = {1,1};
  int P13[2] = {1,0};
  int P14[2] = {0,1};
  int P21[2] = {0,0};
  int P22[2] = {1,1};
  int P23[2] = {1,0};
  int P24[2] = {0,12};
  int P31[2] = {1,0};
  int P32[2] = {-1,0};
  int P33[2] = {0,1};
  int P34[2] = {0,-1};

  printf ("validSquare is %s\n", validSquare (P11, 2, P12, 2, P13, 2, P14, 2) ? "True" : "False");
  printf ("validSquare is %s\n", validSquare (P21, 2, P22, 2, P23, 2, P24, 2) ? "True" : "False");
  printf ("validSquare is %s\n", validSquare (P31, 2, P32, 2, P33, 2, P34, 2) ? "True" : "False");

}

#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
#define SWAP(a,b) {int c; c = a; a = b; b = c;}
#define RED     1
#define GREEN   2
#define BLUE    3

void InitialStartValue (int m, int State, int PreColor, int *Records) {
  int   Color;

  if (m == 0) {
    Records[State] = 1;
    return;
  }
  for (Color = RED; Color <= BLUE; Color++) {
    if (Color != PreColor) {
      InitialStartValue (m - 1, State * 4 + Color, Color, Records);
    }
  }
}
bool IsSupported (int Value1, int Value2, int m) {
  int  Index;

  for (Index = 0; Index < m ; Index++) {
    if (((Value2 >> (2 * Index)) & 3) == 0) {
      return false;
    }
  }
//  printf ("The Value1=%d and Value2=%d compare result....", Value1, Value2);

  for (Index = 0; Index < m ; Index++) {
    if (((Value1 >> (2 * Index)) & 3) == ((Value2 >> (2 * Index)) & 3)) {
//      printf ("((Value1 >> (2 * m)) & 3) == ((Value2 >> (2 * m)) & 3) is %d == %d", ((Value1 >> (2 * Index)) & 3), ((Value2 >> (2 * Index)) & 3));
//      printf ("false1, index is %d\n", Index);
      return false;
    }
  }
  for (Index = 0; Index < m - 1; Index++) {
    if (((Value2 >> (2 * (Index + 1))) & 3) == ((Value2 >> (2 * Index)) & 3)) {
//       printf ("false2\n");
      return false;
    }
  }
//  printf ("true\n");
  return true;


}


//
// You are given two integers m and n. Consider an m x n grid where each cell is initially white.
// You can paint each cell red, green, or blue. All cells must be painted.
//
// Return the number of ways to color the grid with no two adjacent cells having the same color.
// Since the answer can be very large, return it modulo 109 + 7.
//
// Constraints:
//
// 1 <= m <= 5
// 1 <= n <= 1000
//
// Time Limit Exceeded
// 57 / 84 testcases passed
// Last Executed Input
// Use Testcase
// m =
// 5
// n =
// 159
//
int colorTheGrid(int m, int n) {

  int  *Records;
  int  *Temp;
  int   Index;
  int   Row;
  int   Col;
  int   Cnt;
  int   **Memo;
  long long   Result;

  Cnt = 1;
  for (Index = 0; Index < m; Index++) {
    Cnt *= 4;
  }
  Records = calloc (Cnt, sizeof(int));
  Temp    = calloc (Cnt, sizeof(int));

  InitialStartValue (m, 0, 0, Records);


  Memo = calloc (Cnt, sizeof(int *));
  for (Index = 0; Index < Cnt; Index++) {
    Memo[Index] = calloc (Cnt, sizeof(int));
  }
  for (Index = 0; Index < Cnt; Index++) {
    if (Records[Index] == 0) {
      continue;
    }
    for (Row = 0; Row < Cnt; Row++) {
      if (IsSupported (Index, Row, m)) {
        Memo[Row][Index] = 1;
      }
    }
  }
  for (Index = 1; Index < n; Index++) {
    memset (Temp, 0, Cnt * sizeof(Cnt));
    for (Row = 0; Row < Cnt; Row++) {
      for (Col = 0; Col < Cnt; Col++) {
        Temp[Row] += Records[Col] * Memo[Row][Col];
        Temp[Row] = Temp[Row] % 1000000007;
      }
    }
    memcpy (Records, Temp, Cnt * sizeof(int));
  }
  Result = 0;
  for (Index = 0; Index < Cnt; Index++) {
    Result += Records[Index];
  }

  return Result % 1000000007;
}


void
main (
  void
  )
{
//  int nums1[] = {2,0,2,1,1,0};
//  int results1[] = {0,0,1,1,2,2};
//  int nums2[] = {2,0,1};
//  int results2[] = {0,1,2};
  int Res;
  //
  //
  // Example 1:
  //
  //
  // Input: m = 1, n = 1
  // Output: 3
  // Explanation: The three possible colorings are shown in the image above.
  // Example 2:
  //
  //
  // Input: m = 1, n = 2
  // Output: 6
  // Explanation: The six possible colorings are shown in the image above.
  // Example 3:
  //
  // Input: m = 5, n = 5
  // Output: 580986
  //
  Res = colorTheGrid (1, 1);
  if (Res == 3) {
    printf ("The value of colorTheGrid (1, 1) is %d. Test result is passed\n", Res);
  } else {
    printf ("The expected value of colorTheGrid (1, 1) is %d, but the value is %d. Test result is failed\n", 2, Res);
  }

  Res = colorTheGrid (1, 2);
  if (Res == 6) {
    printf ("The value of colorTheGrid (1, 2) is %d. Test result is passed\n", Res);
  } else {
    printf ("The expected value of colorTheGrid (1, 2) is %d, but the value is %d. Test result is failed\n", 6, Res);
  }
  Res = colorTheGrid (2, 1);

  Res = colorTheGrid (5, 5);
  if (Res == 580986) {
    printf ("The value of colorTheGrid (5, 5) is %d. Test result is passed\n", Res);
  } else {
    printf ("The expected value of colorTheGrid (5, 5) is %d, but the value is %d. Test result is failed\n", 58096, Res);
  }

}
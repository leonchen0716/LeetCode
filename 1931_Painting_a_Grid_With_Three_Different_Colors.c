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

typedef struct {
  int  Index;
  int  Value;
} MAP;

void
PrintMap (MAP *Map, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Index is %d and Vaalue is %d\n", Map[Row].Index, Map[Row].Value);
  }
  printf ("\n");
}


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
    if (((Value1 >> (2 * Index)) & 3) == ((Value2 >> (2 * Index)) & 3)) {
      return false;
    }
  }

  return true;
}

void SetMapValueToZeor (MAP *Map, int Cnt) {
  int   Index;

  for (Index = 0; Index < Cnt; Index++) {
    Map[Index].Value = 0;
  }
}

void CopyMapValue (MAP *Dest, MAP *Src, int Cnt) {
  int   Index;

  for (Index = 0; Index < Cnt; Index++) {
    Dest[Index].Value = Src[Index].Value;
  }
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
// Runtime 118    ms   Beats  -%
// Memory  113.09 MB   Beats  -%
//
int colorTheGrid(int m, int n) {
  int  *Records;
  int  *Temp;
  MAP   *Map;
  MAP   *TempMap;
  int   Index;
  int   Row;
  int   Col;
  int   TotalCnt;
  int   Cnt;
  int   **Memo;
  long long   Result;
  int   AllNotZero;

  TotalCnt = 1;
  for (Index = 0; Index < m; Index++) {
    TotalCnt *= 4;
  }
  Records = calloc (TotalCnt, sizeof(int));

  InitialStartValue (m, 0, 0, Records);
  AllNotZero = 0;
  for (Index = 0; Index < TotalCnt; Index++) {
    if (Records[Index] != 0) {
      AllNotZero++;
    }
  }
  //
  // Using map to reduce check.
  // if m = 5, the total count is 4 ^ 5 = 1024.
  // But the valid color is only 48. Threfore only use valid
  // map to do this to reduce unnecessary check.
  //
  Cnt = 0;
  Map = malloc (AllNotZero * sizeof(MAP));
  TempMap = malloc (AllNotZero * sizeof(MAP));
  for (Index = 0; Index < TotalCnt; Index++) {
    if (Records[Index] != 0) {
      Map[Cnt].Index = Index;
      Map[Cnt].Value = 1;
      TempMap[Cnt].Index = Index;
      TempMap[Cnt].Value = 1;
      Cnt++;
    }
  }
  Memo = calloc (TotalCnt, sizeof(int *));
  for (Index = 0; Index < TotalCnt; Index++) {
    Memo[Index] = calloc (TotalCnt, sizeof(int));
  }
  for (Index = 0; Index < Cnt; Index++) {
    for (Row = 0; Row < Cnt; Row++) {
      if (IsSupported (Map[Index].Index, Map[Row].Index, m)) {
        Memo[Map[Row].Index][Map[Index].Index] = 1;
      }
    }
  }
  for (Index = 1; Index < n; Index++) {
    SetMapValueToZeor (TempMap, Cnt);
    for (Row = 0; Row < Cnt; Row++) {
      for (Col = 0; Col < Cnt; Col++) {
        TempMap[Row].Value += Map[Col].Value * Memo[Map[Row].Index][Map[Col].Index];
        TempMap[Row].Value = TempMap[Row].Value % 1000000007;
      }
    }
    CopyMapValue (Map, TempMap, Cnt);
  }

  Result = 0;
  for (Index = 0; Index < Cnt; Index++) {
    Result += Map[Index].Value;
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

  Res = colorTheGrid (5, 5);
  if (Res == 580986) {
    printf ("The value of colorTheGrid (5, 5) is %d. Test result is passed\n", Res);
  } else {
    printf ("The expected value of colorTheGrid (5, 5) is %d, but the value is %d. Test result is failed\n", 58096, Res);
  }

}
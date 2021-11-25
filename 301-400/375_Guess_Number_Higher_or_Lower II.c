#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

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


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

#if 0
int GetMoneyHelper (int Start, int End, int **Dp){
  int  Max;
  int  Result;
  int  Index;

  if (Start >= End) {
    return 0;
  }
  if (Dp[Start][End] != 0) {
    return Dp[Start][End];
  }
  Result = INT_MAX;
  for (Index = Start; Index <= End; Index++) {
    Max = Index +  MAX (GetMoneyHelper (Start, Index - 1, Dp), GetMoneyHelper (Index + 1, End, Dp));
    if (Result > Max) {
      Result = Max;
    }
  }
  Dp[Start][End] = Result;
  return Result;
}
//
// We are playing the Guessing Game. The game will work as follows:
//
// I pick a number between 1 and n.
// You guess a number.
// If you guess the right number, you win the game.
// If you guess the wrong number, then I will tell you whether the number I picked is higher or lower, and you will continue guessing.
// Every time you guess a wrong number x, you will pay x dollars. If you run out of money, you lose the game.
// Given a particular n, return the minimum amount of money you need to guarantee a win regardless of what number I pick.
//
// Runtime: 124 ms
// Memory Usage: 7.9 MB
//
int getMoneyAmount(int n){
  int   **Dp;
  int   Index;
  int   Result;
  //
  // Using DFS to find reuslt and using a Dp double pointer to record the result to
  // improve performance.
  // Max = Max (k + helper (Start, k -1), k + helper (k + 1, end))
  //
  // TO DO: Is possible to covert the recursion version to loop version?
  //
  Dp = (int **)calloc (n + 1, sizeof (int *));
  for (Index = 0; Index < n + 1; Index++) {
    Dp[Index] = (int *)calloc (n + 1, sizeof (int));
  }
  Result = GetMoneyHelper (1, n, Dp);

  PrintTwoDimensionalArray (Dp, n + 1, n + 1);

  for (Index = 0; Index < n + 1; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;

}
#endif
//
// Runtime: 32 ms
// Memory Usage: 7.5 MB
//
int getMoneyAmount(int n){
  int  **Dp;
  int  Index;
  int  Gap;
  int  Start;
  int  End;
  int  Cost;
  int  LeftMax;
  int  RightMax;
  int  Result;

  Dp = (int **)calloc (n + 1, sizeof (int *));
  for (Index = 0; Index < n + 1; Index++) {
    Dp[Index] = (int *)calloc (n + 1, sizeof (int));
  }
  //
  // Fill first backslash first.
  //
  for (Index = 1; Index < n; Index++) {
    Dp[Index][Index + 1] = Index;
  }
  //
  // Using loop and dp to resolve this question.
  // Using n = 5 as example.
  //
  // After filling backslash
  // 0  0  1  0  0  0
  // 0  0  0  2  0  0
  // 0  0  0  0  3  0
  // 0  0  0  0  0  4
  // 0  0  0  0  0  0
  // 0  0  0  0  0  0
  // After Gap is 2
  // 0  0  1  2  0  0
  // 0  0  0  2  3  0
  // 0  0  0  0  3  4
  // 0  0  0  0  0  4
  // 0  0  0  0  0  0
  // 0  0  0  0  0  0
  //
  // After Gap is 3
  // 0  0  1  2  4  0
  // 0  0  0  2  3  6
  // 0  0  0  0  3  4
  // 0  0  0  0  0  4
  // 0  0  0  0  0  0
  // 0  0  0  0  0  0
  //
  // After Gap is 4
  // 0  0  1  2  4  6
  // 0  0  0  2  3  6
  // 0  0  0  0  3  4
  // 0  0  0  0  0  4
  // 0  0  0  0  0  0
  // 0  0  0  0  0  0
  //
  for (Gap = 2; Gap < n; Gap++) {
    for (Start = 1; Start + Gap <= n; Start++) {
      End = Start + Gap;
      Cost = INT_MAX;
      for (Index = Start; Index < End; Index++) {
        LeftMax = Dp[Start][Index - 1];
        RightMax = Index < End ? Dp[Index + 1][End] : 0;
        Cost = MIN(Cost, Index + MAX(LeftMax, RightMax));
      }
      Dp[Start][End] = Cost;
    }
    PrintTwoDimensionalArray (Dp, n + 1, n + 1);
  }
  PrintTwoDimensionalArray (Dp, n + 1, n + 1);
  Result = Dp[1][n];
  for (Index = 0; Index < n + 1; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;
}

//
// Input: n = 10
// Output: 16
// Explanation: The winning strategy is as follows:
// - The range is [1,10]. Guess 7.
//     - If this is my number, your total is $0. Otherwise, you pay $7.
//     - If my number is higher, the range is [8,10]. Guess 9.
//         - If this is my number, your total is $7. Otherwise, you pay $9.
//         - If my number is higher, it must be 10. Guess 10. Your total is $7 + $9 = $16.
//         - If my number is lower, it must be 8. Guess 8. Your total is $7 + $9 = $16.
//     - If my number is lower, the range is [1,6]. Guess 3.
//         - If this is my number, your total is $7. Otherwise, you pay $3.
//         - If my number is higher, the range is [4,6]. Guess 5.
//             - If this is my number, your total is $7 + $3 = $10. Otherwise, you pay $5.
//             - If my number is higher, it must be 6. Guess 6. Your total is $7 + $3 + $5 = $15.
//             - If my number is lower, it must be 4. Guess 4. Your total is $7 + $3 + $5 = $15.
//         - If my number is lower, the range is [1,2]. Guess 1.
//             - If this is my number, your total is $7 + $3 = $10. Otherwise, you pay $1.
//             - If my number is higher, it must be 2. Guess 2. Your total is $7 + $3 + $1 = $11.
// The worst case in all these scenarios is that you pay $16. Hence, you only need $16 to guarantee a win.
// Example 2:
//
// Input: n = 1
// Output: 0
// Explanation: There is only one possible number, so you can guess 1 and not have to pay anything.
// Example 3:
//
// Input: n = 2
// Output: 1
// Explanation: There are two possible numbers, 1 and 2.
// - Guess 1.
//     - If this is my number, your total is $0. Otherwise, you pay $1.
//     - If my number is higher, it must be 2. Guess 2. Your total is $1.
// The worst case is that you pay $1.
//
void
main (
  void
  )
{

//  printf ("The getMoneyAmount (10) is %d\n", getMoneyAmount (10));
//  printf ("The getMoneyAmount (10) is %d\n", getMoneyAmount (1));
//  printf ("The getMoneyAmount (10) is %d\n", getMoneyAmount (2));
  printf ("The getMoneyAmount (10) is %d\n", getMoneyAmount (4));
}


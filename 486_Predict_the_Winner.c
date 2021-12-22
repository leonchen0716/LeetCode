#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
int WinnerHelper (int *nums, int Left, int Right, int **Record) {
  int ChooseLeft;
  int ChooseRight;
  int Result;


  if (Left == Right) {
    return nums[Left];
  }
  if (Record[Left][Right] != INT_MAX) {
    return  Record[Left][Right];
  }
  //
  // Two cases:
  // 1. Player 1 select left sub the max value of the player 2.
  // 2. Player 1 select right sub the max value of the player 2.
  // Since both of players are playing optimally, we should get the
  // max vlaue from case 1 and case2.
  //
  ChooseLeft  = nums[Left]  - WinnerHelper (nums, Left + 1, Right,     Record);
  ChooseRight = nums[Right] - WinnerHelper (nums, Left,     Right - 1, Record);

  Result = ChooseLeft;
  if (Result < ChooseRight) {
    Result = ChooseRight;
  }
  Record[Left][Right] = Result;
  return Result;
}

//
// You are given an integer array nums. Two players are playing a game with this array: player 1 and player 2.
//
// Player 1 and player 2 take turns, with player 1 starting first. Both players start the game with a score of 0.
// At each turn, the player takes one of the numbers from either end of the array (i.e., nums[0] or
// nums[nums.length - 1]) which reduces the size of the array by 1. The player adds the chosen number to their score.
// The game ends when there are no more elements in the array.
//
// Return true if Player 1 can win the game. If the scores of both players are equal, then player 1 is still the
// winner, and you should also return true. You may assume that both players are playing optimally.
//
// Not use DP to record the result.
// Runtime: 120 ms
// Memory Usage: 6.1 MB
//
// Use DP to record the result.
// Runtime: 0 ms
// Memory Usage: 6.2 MB
//
bool PredictTheWinner(int* nums, int numsSize){
  int  **Record;
  int  Index;
  int  Count;
  bool Win;

  //
  // Using recursion method to get the result and we can use
  // DP record to improve performance.
  // Next step:
  // Is it possible to use for loop DP method to get the result?
  //
  Record = malloc (numsSize * sizeof (int *));
  for (Index = 0; Index < numsSize; Index++) {
    Record[Index] = malloc (numsSize * sizeof (int));
    for (Count = 0; Count < numsSize; Count++) {
      Record[Index][Count] = INT_MAX;
    }
  }
  Win = WinnerHelper (nums, 0, numsSize - 1, Record) >= 0;
  for (Index = 0; Index < numsSize; Index++) {
    free (Record[Index]);
  }
  free (Record);
  return Win;
}
#endif
#if 1
//
// You are given an integer array nums. Two players are playing a game with this array: player 1 and player 2.
//
// Player 1 and player 2 take turns, with player 1 starting first. Both players start the game with a score of 0.
// At each turn, the player takes one of the numbers from either end of the array (i.e., nums[0] or
// nums[nums.length - 1]) which reduces the size of the array by 1. The player adds the chosen number to their score.
// The game ends when there are no more elements in the array.
//
// Return true if Player 1 can win the game. If the scores of both players are equal, then player 1 is still the
// winner, and you should also return true. You may assume that both players are playing optimally.
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
bool PredictTheWinner(int* nums, int numsSize){
  int  **Dp;
  int  Row;
  int  Col;
  int  Len;
  bool Win;

  //
  // DP for loop solution from leetcode. need study it.
  // https://leetcode.com/problems/predict-the-winner/discuss/96828/JAVA-9-lines-DP-solution-easy-to-understand-with-improvement-to-O(N)-space-complexity.
  //
  Dp = malloc (numsSize * sizeof (int *));
  for (Row = 0; Row < numsSize; Row++) {
    Dp[Row] = calloc (numsSize, sizeof (int));
    Dp[Row][Row] = nums[Row];
  }
  for (Len = 1; Len < numsSize; Len++) {
    for (Row = 0; Row < numsSize - Len; Row++) {
      Col = Row + Len;
      Dp[Row][Col] = nums[Row] - Dp[Row + 1][Col];
      if (Dp[Row][Col] < nums[Col] - Dp[Row][Col - 1]) {
        Dp[Row][Col] = nums[Col] - Dp[Row][Col - 1];
      }
    }
  }
  Win = Dp[0][numsSize - 1] >= 0;
  for (Row = 0; Row < numsSize; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Win;
}
#endif
//
// Example 1:
//
// Input: nums = [1,5,2]
// Output: false
// Explanation: Initially, player 1 can choose between 1 and 2.
// If he chooses 2 (or 1), then player 2 can choose from 1 (or 2) and 5. If player 2 chooses 5, then player 1 will be left with 1 (or 2).
// So, final score of player 1 is 1 + 2 = 3, and player 2 is 5.
// Hence, player 1 will never be the winner and you need to return false.
// Example 2:
//
// Input: nums = [1,5,233,7]
// Output: true
// Explanation: Player 1 first chooses 1. Then player 2 has to choose between 5 and 7. No matter which number player 2 choose, player 1 can choose 233.
// Finally, player 1 has more score (234) than player 2 (12), so you need to return True representing player1 can win.
//
void
main (
  void
  )
{
  int Nums1[3] = {1,5,2};
  int Nums2[4] = {1,5,233,7};


  printf ("The PredictTheWinner is player %d\n", PredictTheWinner (Nums1, 3) == true ? 1 : 2);
  printf ("The PredictTheWinner is player %d\n", PredictTheWinner (Nums2, 4) == true ? 1 : 2);
}




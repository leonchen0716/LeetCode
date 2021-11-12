#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

int mPick = 0;
int guess (int n) {
  if (mPick < n) {
    return -1;
  } else if (mPick > n) {
    return 1;
  }
  return 0;
}
//
// We are playing the Guess Game. The game is as follows:
//
// I pick a number from 1 to n. You have to guess which number I picked.
//
// Every time you guess wrong, I will tell you whether the number I picked is higher or lower than your guess.
//
// You call a pre-defined API int guess(int num), which returns 3 possible results:
//
// -1: The number I picked is lower than your guess (i.e. pick < num).
// 1: The number I picked is higher than your guess (i.e. pick > num).
// 0: The number I picked is equal to your guess (i.e. pick == num).
// Return the number that I picked.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int guessNumber(int n){
  int  Left;
  int  Right;
  int  Mid;

  //
  // using binary search to find result.
  //
  Left = 1;
  Right = n;
  while (true) {
    Mid = Left + (Right - Left) / 2;
    if (guess (Mid) == 0) {
      return Mid;
    }
    if (guess (Mid) == -1) {
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return Mid;
}
//
// Example 1:
//
// Input: n = 10, pick = 6
// Output: 6
// Example 2:
//
// Input: n = 1, pick = 1
// Output: 1
// Example 3:
//
// Input: n = 2, pick = 1
// Output: 1
// Example 4:
//
// Input: n = 2, pick = 2
// Output: 2
//
void
main (
  void
  )
{
  mPick = 6;
  printf ("The guessNumber is %d\n", guessNumber (10));
  mPick = 1;
  printf ("The guessNumber is %d\n", guessNumber (1));
  mPick = 1;
  printf ("The guessNumber is %d\n", guessNumber (2));
  mPick = 2;
  printf ("The guessNumber is %d\n", guessNumber (2));
  printf ("The guessNumber is %d\n", guessNumber (9000));

}


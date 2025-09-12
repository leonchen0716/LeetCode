#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
//
// Alice and Bob are playing a game on a string.
//
// You are given a string s, Alice and Bob will take turns playing the following game where Alice starts first:
//
// On Alice's turn, she has to remove any non-empty substring from s that contains an odd number of vowels.
// On Bob's turn, he has to remove any non-empty substring from s that contains an even number of vowels.
// The first player who cannot make a move on their turn loses the game. We assume that both Alice and Bob play optimally.
//
// Return true if Alice wins the game, and false otherwise.
//
// The English vowels are: a, e, i, o, and u.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters.
//
// Runtime  0     ms  Beats   100.00%
// Memory   11.02 MB  Beats  2.38%
 //
bool doesAliceWin(char* s) {
  while (*s != 0) {
    if (*s == 'a' || *s == 'e' || *s == 'i' || *s == 'o' ||  *s == 'u') {
      return true;
    }
    s++;
  }
  return false;
}

int
main (
  void
  )
{
  bool Result;
  //
  //Example 1:
  //
  //Input: s = "leetcoder"
  //
  //Output: true
  //
  //Explanation:
  //Alice can win the game as follows:
  //
  //Alice plays first, she can delete the underlined substring in s = "leetcoder" which contains 3 vowels. The resulting string is s = "der".
  //Bob plays second, he can delete the underlined substring in s = "der" which contains 0 vowels. The resulting string is s = "er".
  //Alice plays third, she can delete the whole string s = "er" which contains 1 vowel.
  //Bob plays fourth, since the string is empty, there is no valid play for Bob. So Alice wins the game.
  //Example 2:
  //
  //Input: s = "bbcd"
  //
  //Output: false
  //
  //Explanation:
  //There is no valid play for Alice in her first turn, so Alice loses the game.
  //
  printf ("\n\n");

  Result = doesAliceWin ("leetcoder");
  if (Result) {
    printf ("The test reuslt is passed, Alice win\n");
  } else {
    printf ("The test reuslt is failed, Expected Alic win, but it is Bob win\n");
  }

  Result = doesAliceWin ("bbcd");
  if (!Result) {
    printf ("The test reuslt is passed, Bob win\n");
  } else {
    printf ("The test reuslt is failed, Expected Bob win, but it is Alice win\n");
  }


  return 0;
}
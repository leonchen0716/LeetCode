#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#define NONE   0x00
#define LEFT   0x01
#define RIGHT  0x02


int GetState (char Char) {

  if (Char == 'L') {
    return  LEFT;
  } else if (Char == 'R') {
    return  RIGHT;
  }
  return NONE;
}
//
//
// There are n dominoes in a line, and we place each domino vertically upright. In the beginning, we
// simultaneously push some of the dominoes either to the left or to the right.
//
// After each second, each domino that is falling to the left pushes the adjacent domino on the left.
// Similarly, the dominoes falling to the right push their adjacent dominoes standing on the right.
//
// When a vertical domino has dominoes falling on it from both sides, it stays still due to the balance
// of the forces.
//
// For the purposes of this question, we will consider that a falling domino expends no additional force
// to a falling or already fallen domino.
//
// You are given a string dominoes representing the initial state where:
//
// dominoes[i] = 'L', if the ith domino has been pushed to the left,
// dominoes[i] = 'R', if the ith domino has been pushed to the right, and
// dominoes[i] = '.', if the ith domino has not been pushed.
// Return a string representing the final state.
//
// n == dominoes.length
// 1 <= n <= 10^5
// dominoes[i] is either 'L', 'R', or '.'.
//
// Runtime  0     ms    Beats  100.00%
// Memory   10.40 MB    Beats  92.86%
//
char* pushDominoes(char* dominoes) {
  int  Left;
  int  Right;
  int  TempRight;
  int  LeftState;
  int  RightState;

  RightState = NONE;
  LeftState  = NONE;
  for (Left = -1, Right = 0; dominoes[Right] != 0; Right++) {
    //
    // Get Right character first.
    //
    RightState = GetState (dominoes[Right]);
    //
    // If RightSate is RIGHT, we need do two checks.
    // (1). If LeftSate is RIGHT, fill range between left and right to 'L' and set Left = Right and LeftState to RIGHT.
    // (2). If LeftSate is not RIGHT (NONE or LEFT),  set Left = Right and LeftState to RIGHT.
    //
    if (RightState == RIGHT) {
      if (LeftState == RIGHT) {
        for (Left++; Left < Right; Left++) {
          dominoes[Left] = 'R';
        }
      }
      LeftState = RIGHT;
      Left = Right;
    //
    // If LeftState is NONE or LEFT case, we need do two checks.
    // (1). If RightState is LEFT, fill range between left and right to 'L' and set Left = Right and LeftState to LEFT.
    // (2). Do notthing if RightState is not LEFT.
    //
    } else if (LeftState == NONE || LeftState == LEFT) {
      if (RightState == LEFT) {
        for (Left++; Left < Right; Left++) {
          dominoes[Left] = 'L';
        }
        LeftState = LEFT;
        Left = Right;
      }
    //
    // If LeftState is RIGHT case, we need do two checks.
    // (1). If RightState is LEFT, fill range between left and right with from Left as 'L' and from Right as 'Right'.
    // (2). Do notthing if RightState is not LEFT.
    //
    } else {
      if (RightState == LEFT) {
        TempRight = Right;
        while (Left < Right - 2) {
          Left++;
          dominoes[Left]  = 'R';
          Right--;
          dominoes[Right] = 'L';
        }
        Left      = TempRight;
        Right     = TempRight;
        LeftState = NONE;
      }
    }
  }
  //
  // Fill last part as 'R' if LeftState is RIGHT.
  //
  if (LeftState == RIGHT) {
    for (Left++; Left < Right; Left++) {
      dominoes[Left] = 'R';
    }
  }

  return dominoes;
}

int
main (
  void
  )
{
  char *Str1 = "RR.L";
  char *Str2 = ".L.R...LR..L..";
  char *Str3 = "R.R.L";
  char *Str4 = "R..L..R..LR.R.R.....";
  char *Str;
  //
  //  Example 1:
  //
  //  Input: dominoes = "RR.L"
  //  Output: "RR.L"
  //  Explanation: The first domino expends no additional force on the second domino.
  //  Example 2:
  //
  //
  //  Input: dominoes = ".L.R...LR..L.."
  //  Output: "LL.RR.LLRRLL.."
  //
  printf ("\n\n");

//  Str = pushDominoes (Str1);
//  if (strcmp (Str, "RR.L") == 0) {
//    printf ("The pushDominoes string is \"RR.L\" and result is passed.\n");
//  } else {
//    printf ("The pushDominoes expected string is \"RR.L\" but the result is \"%s\" so it is failed.\n", Str);
//  }
//
//  Str = pushDominoes (Str2);
//  if (strcmp (Str, "LL.RR.LLRRLL..") == 0) {
//    printf ("The pushDominoes string is \"LL.RR.LLRRLL..\" and result is passed.\n");
//  } else {
//    printf ("The pushDominoes expected string is \"LL.RR.LLRRLL..\" but the result is \"%s\" so it is failed.\n", Str);
//  }
//
//  Str = pushDominoes (Str3);
//  if (strcmp (Str, "RRR.L") == 0) {
//    printf ("The pushDominoes string is \"RRR.L\" and result is passed.\n");
//  } else {
//    printf ("The pushDominoes expected string is \"RRR.L\" but the result is \"%s\" so it is failed.\n", Str);
//  }

  Str = pushDominoes (Str4);
  if (strcmp (Str, "RRLL..RRLLRRRRRRRRRR") == 0) {
    printf ("The pushDominoes string is \"RRLL..RRLLRRRRRRRRRR\" and result is passed.\n");
  } else {
    printf ("The pushDominoes expected string is \"RRLL..RRLLRRRRRRRRRR\" but the result is \"%s\" so it is failed.\n", Str);
  }

}
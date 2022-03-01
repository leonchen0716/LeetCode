#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
//
// There is a robot starting at the position (0, 0), the origin, on
// a 2D plane. Given a sequence of its moves, judge if this robot ends
//   up at (0, 0) after it completes its moves.
//
// You are given a string moves that represents the move sequence of the
// robot where moves[i] represents its ith move. Valid moves are 'R' (right),
// 'L' (left), 'U' (up), and 'D' (down).
//
// Return true if the robot returns to the origin after it finishes all of its
//   moves, or false otherwise.
//
// Note: The way that the robot is "facing" is irrelevant. 'R' will always make
// the robot move to the right once, 'L' will always make it move left, etc. Also,
// assume that the magnitude of the robot's movement is the same for each move.
//
// Runtime: 3 ms
// Memory Usage: 6.1 MB
//
bool judgeCircle(char * moves){
  int Left;
  int Up;

  Left = 0;
  Up   = 0;
  while (*moves != 0) {
    if (*moves == 'L') {
      Left++;
    } else if (*moves == 'R') {
      Left--;
    } else if (*moves == 'U') {
      Up++;
    } else {
      Up--;
    }
    moves++;
  }
  return Left == 0 && Up == 0;
}

//
//Example 1:
//
//Input: moves = "UD"
//Output: true
//Explanation: The robot moves up once, and then down once. All moves have the same magnitude, so it ended
//up at the origin where it started. Therefore, we return true.
//Example 2:
//
//Input: moves = "LL"
//Output: false
//Explanation: The robot moves left twice. It ends up two "moves" to the left of the origin. We return false
//because it is not at the origin at the end of its moves.
//
void
main (
  void
  )
{
  printf ("judgeCircle is \"%s\"\n", judgeCircle ("UD") ? "True" : "False");
  printf ("judgeCircle is \"%s\"\n", judgeCircle ("LL") ? "True" : "False");
}



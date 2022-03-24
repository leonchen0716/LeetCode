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
// You are keeping score for a baseball game with strange rules. The game consists of
// several rounds, where the scores of past rounds may affect future rounds' scores.
//
// At the beginning of the game, you start with an empty record. You are given a list of
// strings ops, where ops[i] is the ith operation you must apply to the record and is one
// of the following:
//
// An integer x - Record a new score of x.
// "+" - Record a new score that is the sum of the previous two scores. It is guaranteed
// there will always be two previous scores.
// "D" - Record a new score that is double the previous score. It is guaranteed there will
// always be a previous score.
// "C" - Invalidate the previous score, removing it from the record. It is guaranteed there
// will always be a previous score.
// Return the sum of all the scores on the record.
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
int calPoints(char ** ops, int opsSize){
  int  *Record;
  int  Cnt;
  int  Total;
  int  Index;

  Record = malloc (opsSize * sizeof (int));
  Cnt = 0;
  for (Index = 0; Index < opsSize; Index++) {
    if (ops[Index][0] == 'C') {
      Cnt--;
    } else if (ops[Index][0] == 'D') {
      Record[Cnt] = Record[Cnt - 1] * 2;
      Cnt++;
    } else if (ops[Index][0] == '+') {
      Record[Cnt] = Record[Cnt - 1] + Record[Cnt - 2];
      Cnt++;
    } else {
      Record[Cnt] = atoi (ops[Index]);
      Cnt++;
    }
  }
  Total = 0;
  for (Index = 0; Index < Cnt; Index++) {
    Total += Record[Index];
  }
  free (Record);
  return Total;
}
//
// Example 1:
//
// Input: ops = ["5","2","C","D","+"]
// Output: 30
// Explanation:
// "5" - Add 5 to the record, record is now [5].
// "2" - Add 2 to the record, record is now [5, 2].
// "C" - Invalidate and remove the previous score, record is now [5].
// "D" - Add 2 * 5 = 10 to the record, record is now [5, 10].
// "+" - Add 5 + 10 = 15 to the record, record is now [5, 10, 15].
// The total sum is 5 + 10 + 15 = 30.
// Example 2:
//
// Input: ops = ["5","-2","4","C","D","9","+","+"]
// Output: 27
// Explanation:
// "5" - Add 5 to the record, record is now [5].
// "-2" - Add -2 to the record, record is now [5, -2].
// "4" - Add 4 to the record, record is now [5, -2, 4].
// "C" - Invalidate and remove the previous score, record is now [5, -2].
// "D" - Add 2 * -2 = -4 to the record, record is now [5, -2, -4].
// "9" - Add 9 to the record, record is now [5, -2, -4, 9].
// "+" - Add -4 + 9 = 5 to the record, record is now [5, -2, -4, 9, 5].
// "+" - Add 9 + 5 = 14 to the record, record is now [5, -2, -4, 9, 5, 14].
// The total sum is 5 + -2 + -4 + 9 + 5 + 14 = 27.
// Example 3:
//
// Input: ops = ["1"]
// Output: 1
//
void
main (
  void
  )
{
  char *Ops1[] = {"5","2","C","D","+"};
  char *Ops2[] = {"5","-2","4","C","D","9","+","+"};
  char *Ops3[] = {"1"};

  printf ("calPoints is %d\n", calPoints (Ops1, 5));
  printf ("calPoints is %d\n", calPoints (Ops2, 8));
  printf ("calPoints is %d\n", calPoints (Ops3, 1));
}

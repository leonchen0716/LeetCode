#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
// There are n bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.
//
// On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on).
// For the ith round, you toggle every i bulb. For the nth round, you only toggle the last bulb.
//
// Return the number of bulbs that are on after n rounds.
//
// Runtime: 0 ms
// Memory Usage: 5.3 MB
//
int bulbSwitch(int n){
//
//  The explanation from leetcode. This is more like a math question than a
//  programming question........
//  We are toggling the nth bulb that much number of times as much there are factors of it.
//  Thus number i with even number of factors will be off and bulb at number j with odd
//  number of factors will be on.
//  And only square numbers have odd number of factors. E.g 1(only 1), 4(1,2,4) ,
//  9(1,3,9), 16(1,2,4,8,16)...and so on...thus we have to find number of perfect squares
//  within n which can be simply reduced to square root of n.
//
  return sqrt(n);
}


int
main (
  void
  )
{
  //Input: n = 3
  //Output: 1
  //Explanation: At first, the three bulbs are [off, off, off].
  //After the first round, the three bulbs are [on, on, on].
  //After the second round, the three bulbs are [on, off, on].
  //After the third round, the three bulbs are [on, off, off].
  //So you should return 1 because there is only one bulb is on.
  //
  //Input: n = 0
  //Output: 0
  //
  //Input: n = 1
  //Output: 1


  printf ("The result is %d\n", bulbSwitch (3));
  printf ("The result is %d\n", bulbSwitch (0));
  printf ("The result is %d\n", bulbSwitch (1));
}









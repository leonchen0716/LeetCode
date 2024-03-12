#include <stdio.h>
#include <stdbool.h>


/*
Hope it will help you to understand :
Based on this picture, we can use DP algorithm to get the result.
(1). Initialize 0 and 1 case.
(2). Calculate n case from 2 to n.

    n = 0;     null

    count[0] = 1


    n = 1;      1

    count[1] = 1


    n = 2;     __1__       			      __2__
    		      /     \					       /     \
    		 count[0] count[1]	   	count[1]  count[0]

    count[2] = (1 * 1) + (1 * 1) = 2



    n = 3;   __1__				        __2__	            __3__
    		    /     \		           /     \			     /     \
    		  count[0] count[2] count[1]  count[1]  count[2] count[0]

    count[3] = (1 *2) + (1 * 1) + (2 * 1)  = 5



    n = 4;   __1__  					    __2__					   ___3___
    		    /     \				       /     \					/		    \
    		count[0] count[3]	   count[1] count[2]  count[2] count[1]

            __4__
           /     \
        count[3] count[0]

    count[4] = (1 * 5) + (1 * 2) + (2 * 1) + (5 * 1) = 14


And  so on...
*/

//
// Given an integer n, return the number of structurally unique BST's (binary search trees) which
// has exactly n nodes of unique values from 1 to n.
//
int numTrees(int n){
  int   Index1;
  int   Index;
  int   Record[20] = {0};

  if (n == 0 || n == 1) {
    return 1;
  }
  //
  // Two steps to get result:
  // (1). Initialize 0 and 1 case.
  // (2). Calculate n case from 2 to n.
  //
  Record[0] = 1;
  Record[1] = 1;
  for (Index = 2; Index <= n; Index++) {
    for (Index1 = 1; Index1 <= Index; Index1++) {
      Record[Index] += Record[Index1 - 1] * Record[Index - Index1];
    }
  }
  return Record[n];
}


int
main (
  void
  )
{
  int   Index;

  for (Index = 19; Index >= 0; Index--) {
    printf ("The result is %d\n", numTrees (Index));
  }
}
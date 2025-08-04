#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


typedef struct {
   int Value;
   int Cnt;
} DATA;
//
// You are visiting a farm that has a single row of fruit trees arranged from left to right. The trees are
// represented by an integer array fruits where fruits[i] is the type of fruit the ith tree produces.
//
// You want to collect as much fruit as possible. However, the owner has some strict rules that you must follow:
//
// You only have two baskets, and each basket can only hold a single type of fruit. There is no limit on the
// amount of fruit each basket can hold.
// Starting from any tree of your choice, you must pick exactly one fruit from every tree (including the start tree)
// while moving to the right. The picked fruits must fit in one of your baskets.
// Once you reach a tree with fruit that cannot fit in your baskets, you must stop.
//
// Given the integer array fruits, return the maximum number of fruits you can pick.
//
// Constraints:
//
// 1 <= fruits.length <= 105
// 0 <= fruits[i] < fruits.length
//
// Runtime  0     ms   Beats  100.00%
// Memory   13.97 MB   Beats  13.64%
//
int totalFruit(int* fruits, int fruitsSize) {
  DATA  Data[2] = {{-1, 0}, {-1, 0}};
  int   Right;
  int   Left;
  int   Max;

  //
  // Put 2 types fruits to basket as many as possible.
  //
  Max = 0;
  for (Right = 0; Right < fruitsSize; Right++) {
    if (Data[0].Value == -1 || Data[0].Value == fruits[Right]) {
      Data[0].Value = fruits[Right];
      Data[0].Cnt++;
    } else if (Data[1].Value == -1 || Data[1].Value == fruits[Right]) {
      Data[1].Value = fruits[Right];
      Data[1].Cnt++;
    } else {
      break;
    }
  }
  //
  // return as soon as possible.
  //
  Max = Data[0].Cnt + Data[1].Cnt;
  if (Right == fruitsSize) {
    return Max;
  }

  Left = 0;
  for (; Right < fruitsSize; Right++) {

    if (Data[0].Value != fruits[Right] && Data[1].Value != fruits[Right])
      //
      // if all of two baskets already put two different types fruit and new
      // new type fruits is coming. try to removing one types fruit from basket.
      // By using sliding window from left.
      //
      while (Left < Right - 1) {
        Left++;
        if (Data[0].Value == fruits[Left - 1]) {
          Data[0].Cnt--;
          if (Data[0].Cnt == 0) {
            Data[0].Value = -1;
            break;
          }
        } else {
          Data[1].Cnt--;
          if (Data[1].Cnt == 0) {
            Data[1].Value = -1;
            break;
          }
        }
      }
    }
    //
    // Put new fruit to basket.
    //
    if (Data[0].Value == fruits[Right] || Data[0].Value == -1) {
      Data[0].Value = fruits[Right];
      Data[0].Cnt++;
    } else {
      Data[1].Value = fruits[Right];
      Data[1].Cnt++;
    }
    //
    // Check if the new value is larger than max.
    //
    if (Max < Data[0].Cnt + Data[1].Cnt) {
      Max = Data[0].Cnt + Data[1].Cnt;
    }
  }
  return Max;
}

int
main (
  void
  )
{
  int  nums1[] = {1,2,1};
  int  nums2[] = {0,1,2,2};
  int  nums3[] = {1,2,3,2,2};
  int  nums4[] = {6,2,1,1,3,6,6};
  int  Result;
  //
  // Example 1:
  //
  // Input: fruits = [1,2,1]
  // Output: 3
  // Explanation: We can pick from all 3 trees.
  // Example 2:
  //
  // Input: fruits = [0,1,2,2]
  // Output: 3
  // Explanation: We can pick from trees [1,2,2].
  // If we had started at the first tree, we would only pick from trees [0,1].
  // Example 3:
  //
  // Input: fruits = [1,2,3,2,2]
  // Output: 4
  // Explanation: We can pick from trees [2,3,2,2].
  // If we had started at the first tree, we would only pick from trees [1,2].
  //
  printf ("\n\n");




  Result = totalFruit (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  Result = totalFruit (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }


  Result = totalFruit (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 4, Result);
  }

  Result = totalFruit (nums4, sizeof (nums4) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  return 0;
}
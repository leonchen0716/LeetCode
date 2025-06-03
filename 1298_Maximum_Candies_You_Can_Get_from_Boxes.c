#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


PrintDoulbePointer (int ** matrix, int matrixSize) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; matrix[Row][Col] != -1; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}
#if 0
//
// You have n boxes labeled from 0 to n - 1. You are given four arrays: status, candies, keys,
// and containedBoxes where:
//
// status[i] is 1 if the ith box is open and 0 if the ith box is closed,
// candies[i] is the number of candies in the ith box,
// keys[i] is a list of the labels of the boxes you can open after opening the ith box.
// containedBoxes[i] is a list of the boxes you found inside the ith box.
// You are given an integer array initialBoxes that contains the labels of the boxes you initially
// have. You can take all the candies in any open box and you can use the keys in it to open new boxes
// and you also can use the boxes you find in it.
//
// Return the maximum number of candies you can get following the rules above.
//
// Constraints:
//
// n == status.length == candies.length == keys.length == containedBoxes.length
// 1 <= n <= 1000
// status[i] is either 0 or 1.
// 1 <= candies[i] <= 1000
// 0 <= keys[i].length <= n
// 0 <= keys[i][j] < n
// All values of keys[i] are unique.
// 0 <= containedBoxes[i].length <= n
// 0 <= containedBoxes[i][j] < n
// All values of containedBoxes[i] are unique.
// Each box is contained in one box at most.
// 0 <= initialBoxes.length <= n
// 0 <= initialBoxes[i] < n
//
// Runtime  9     ms  Beats  -%
// Memory   19.47 MB  Beats  33.33%
//
int maxCandies(int* status, int statusSize, int* candies, int candiesSize,
               int** keys, int keysSize, int* keysColSize,
               int** containedBoxes, int containedBoxesSize, int* containedBoxesColSize,
               int* initialBoxes, int initialBoxesSize) {

  int *Queue;
  int *Reachable;
  int  Front;
  int  Rare;
  int  Result;
  int  Current;
  int  Index;

  Queue = malloc (statusSize * sizeof(int));
  Reachable = calloc (statusSize, sizeof(int));
  Front = 0;
  Rare  = 0;
  for (Index = 0; Index < initialBoxesSize; Index++) {
    Reachable[initialBoxes[Index]] = 1;
    if (status[initialBoxes[Index]] == 1) {
      Queue[Rare++] = initialBoxes[Index];
    }
  }
  Result = 0;
  while (Front < Rare) {
    Current = Queue[Front++];
    Result += candies[Current];
    //
    // Change the status from lock to open if found key.
    // only found key to change box from lock to open and box is reachable can added to queue.
    //
    for (Index = 0; Index < keysColSize[Current]; Index++) {
      if (status[keys[Current][Index]] == 0 && Reachable[keys[Current][Index]]) {
        Queue[Rare++] = keys[Current][Index];
      }
      status[keys[Current][Index]] = 1;
    }
    //
    // Change the box to reachable if found box.
    // If the found box has key, add to queue.
    //
    for (Index = 0; Index < containedBoxesColSize[Current]; Index++) {
      Reachable[containedBoxes[Current][Index]] = 1;
      if (status[containedBoxes[Current][Index]] == 1) {
        Queue[Rare++] = containedBoxes[Current][Index];
      }
    }
  }
  free (Queue);
  free (Reachable);
  return Result;
}
#endif
//
// You have n boxes labeled from 0 to n - 1. You are given four arrays: status, candies, keys,
// and containedBoxes where:
//
// status[i] is 1 if the ith box is open and 0 if the ith box is closed,
// candies[i] is the number of candies in the ith box,
// keys[i] is a list of the labels of the boxes you can open after opening the ith box.
// containedBoxes[i] is a list of the boxes you found inside the ith box.
// You are given an integer array initialBoxes that contains the labels of the boxes you initially
// have. You can take all the candies in any open box and you can use the keys in it to open new boxes
// and you also can use the boxes you find in it.
//
// Return the maximum number of candies you can get following the rules above.
//
// Constraints:
//
// n == status.length == candies.length == keys.length == containedBoxes.length
// 1 <= n <= 1000
// status[i] is either 0 or 1.
// 1 <= candies[i] <= 1000
// 0 <= keys[i].length <= n
// 0 <= keys[i][j] < n
// All values of keys[i] are unique.
// 0 <= containedBoxes[i].length <= n
// 0 <= containedBoxes[i][j] < n
// All values of containedBoxes[i] are unique.
// Each box is contained in one box at most.
// 0 <= initialBoxes.length <= n
// 0 <= initialBoxes[i] < n
//
// Runtime   4     ms    Beats   33.33%
// Memory    19.41 MB    Beats   33.33%
//
int maxCandies(int* status, int statusSize, int* candies, int candiesSize,
               int** keys, int keysSize, int* keysColSize,
               int** containedBoxes, int containedBoxesSize, int* containedBoxesColSize,
               int* initialBoxes, int initialBoxesSize) {

  int *Queue;
  int  Front;
  int  Rare;
  int  Result;
  int  Current;
  int  Index;
  //
  // Using bit map to resolve this problem.
  // Bit 0 - 1 is open 0 is locked.
  // Bit 1 - 1 is reacable 0 is not reachable.
  // Bit 2 - 1 is already counted 0 is not counted.
  //
  Queue = malloc (statusSize * sizeof(int));
  Front = 0;
  Rare  = 0;
  for (Index = 0; Index < initialBoxesSize; Index++) {
    status[initialBoxes[Index]] |= 2;
    if (status[initialBoxes[Index]] == 3) {
      Queue[Rare++] = initialBoxes[Index];
      status[initialBoxes[Index]] |= 4;
    }
  }
  Result = 0;
  while (Front < Rare) {
    Current = Queue[Front++];
    Result += candies[Current];
    //
    // Change the status from lock to open if found key.
    // only found key to change box from lock to open and box is reachable can added to queue.
    //
    for (Index = 0; Index < keysColSize[Current]; Index++) {
      status[keys[Current][Index]] |= 1;
      if (status[keys[Current][Index]] == 3) {
        Queue[Rare++] = keys[Current][Index];
        status[keys[Current][Index]] |= 4;
      }

    }
    //
    // Change the box to reachable if found box.
    // If the found box has key, add to queue.
    //
    for (Index = 0; Index < containedBoxesColSize[Current]; Index++) {
      status[containedBoxes[Current][Index]] |= 2;
      if (status[containedBoxes[Current][Index]] == 3) {
        Queue[Rare++] = containedBoxes[Current][Index];
        status[containedBoxes[Current][Index]] |= 4;
      }
    }
  }
  free (Queue);
  return Result;
}
int
main (
  void
  )
{
  int  Result;
  int  status1[] = {1,0,1,0};
  int  candies1[] = {7,5,4,100};
  int  **keys1;
  int  keys12[] = {1};
  int  keyCol1[] = {0,0,1,0};
  int  **containBoxes1;
  int  candiesCol1[] = {2,1,0,0};
  int  status2[] = {1,0,0,0,0,0};
  int  candies2[] = {1,1,1,1,1,1};
  int  **keys2;
  int  keyCol2[] = {5,0,0,0,0,0};
  int  **containBoxes2;
  int  candiesCol2[] = {5,0,0,0,0,0};
  int  Init[] = {0};
  int  Index;

  //
  //Example 1:
  //
  //Input: status = [1,0,1,0], candies = [7,5,4,100], keys = [[],[],[1],[]], containedBoxes = [[1,2],[3],[],[]], initialBoxes = [0]
  //Output: 16
  //Explanation: You will be initially given box 0. You will find 7 candies in it and boxes 1 and 2.
  //Box 1 is closed and you do not have a key for it so you will open box 2. You will find 4 candies and a key to box 1 in box 2.
  //In box 1, you will find 5 candies and box 3 but you will not find a key to box 3 so box 3 will remain closed.
  //Total number of candies collected = 7 + 4 + 5 = 16 candy.
  //Example 2:
  //
  //Input: status = [1,0,0,0,0,0], candies = [1,1,1,1,1,1], keys = [[1,2,3,4,5],[],[],[],[],[]], containedBoxes = [[1,2,3,4,5],[],[],[],[],[]], initialBoxes = [0]
  //Output: 6
  //Explanation: You have initially box 0. Opening it you can find boxes 1,2,3,4 and 5 and their keys.
  //The total number of candies will be 6.
  //
  //

  printf ("\n\n");

  keys1 = malloc (4 * sizeof(int *));
  for (Index = 0; Index < 4; Index++) {
    if (keyCol1[Index] == 0) {
      keys1[Index] = NULL;
    } else {
      keys1[Index] = malloc (keyCol1[Index] * sizeof(int));
      keys1[Index][0] = 1;
    }
  }

  containBoxes1 = malloc (4 * sizeof(int *));
  for (Index = 0; Index < 4; Index++) {
    if (candiesCol1[Index] == 0) {
      containBoxes1[Index] = NULL;
    } else {
      containBoxes1[Index] = malloc (candiesCol1[Index] * sizeof(int));
      if (Index == 0) {
        containBoxes1[Index][0] = 1;
        containBoxes1[Index][1] = 2;
      } else {
        containBoxes1[Index][0] = 3;
      }
    }
  }

  Result = maxCandies (
             status1, sizeof(status1) / sizeof(int), candies1, sizeof(candies1) / sizeof(int),
             keys1, 4, keyCol1, containBoxes1, 4, candiesCol1, Init, 1);
  if (Result == 16) {
    printf ("The test result is passed and the value is %d\n", Result);
  } else {
    printf ("The test result is failed and the expected value is %d but the value is %d\n", 16, Result);
  }
  return 0;
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %d\n", Row, matrix[Row]);
  }
  printf ("\n");
}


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

#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// You are given a 0-indexed integer array players, where players[i] represents the ability of the ith
// player. You are also given a 0-indexed integer array trainers, where trainers[j] represents the training
// capacity of the jth trainer.
//
// The ith player can match with the jth trainer if the player's ability is less than or equal to the trainer's
// training capacity. Additionally, the ith player can be matched with at most one trainer, and the jth trainer
// can be matched with at most one player.
//
// Return the maximum number of matchings between players and trainers that satisfy these conditions.
//
// Constraints:
//
// 1 <= players.length, trainers.length <= 105
// 1 <= players[i], trainers[j] <= 109
//
//
// Runtime  52    ms Beats 82.61%
// Memory   17.96 MB Beats 43.48%
//
int matchPlayersAndTrainers(int* players, int playersSize, int* trainers, int trainersSize) {
  int  P;
  int  T;
  int  Cnt;

  //
  // Greedy : Sort palyers and trainers from small to large.
  // Max ability trainer chooses largest trainer can be train..
  //
  qsort (players, playersSize, sizeof (int), cmp);
  qsort (trainers, trainersSize, sizeof (int), cmp);

  Cnt = 0;
  P   = playersSize - 1;
  for (T = trainersSize - 1; T >= 0; T--) {
    while (P >= 0 && trainers[T] < players[P]) {
      P--;
    }
    if (P < 0) {
      break;
    }
    P--;
    Cnt++;
  }

  return Cnt;
}
#endif
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// You are given a 0-indexed integer array players, where players[i] represents the ability of the ith
// player. You are also given a 0-indexed integer array trainers, where trainers[j] represents the training
// capacity of the jth trainer.
//
// The ith player can match with the jth trainer if the player's ability is less than or equal to the trainer's
// training capacity. Additionally, the ith player can be matched with at most one trainer, and the jth trainer
// can be matched with at most one player.
//
// Return the maximum number of matchings between players and trainers that satisfy these conditions.
//
// Constraints:
//
// 1 <= players.length, trainers.length <= 105
// 1 <= players[i], trainers[j] <= 109
//
//
// Runtime  65 ms     Beats 8.70%
// Memory   17.89  MB Beats 78.26%
//
//
int matchPlayersAndTrainers(int* players, int playersSize, int* trainers, int trainersSize) {
  int  P;
  int  T;

  //
  // Greedy : Sort palyers and trainers from small to large.
  // Min ability trainer chooses smallest trainer can be trained..
  // Continue do tthis and all of the player can be trained is result.
  //
  qsort (players, playersSize, sizeof (int), cmp);
  qsort (trainers, trainersSize, sizeof (int), cmp);

  P   = 0;
  for (T = 0; T < trainersSize && P < playersSize; T++ ) {
    P += trainers[T] >= players[P];
  }

  return P;
}


int
main (
  void
  )
{
  int          Players1[] = {4,7,9};
  int          Players2[] = {1,1,1};
  int          Trainer1[] = {8,2,5,8};
  int          Trainer2[] = {10};
  int          Result;
  int          **Meetings;
  int          Col;
  int          Index;

  //
  // Example 1:
  //
  // Input: players = [4,7,9], trainers = [8,2,5,8]
  // Output: 2
  // Explanation:
  // One of the ways we can form two matchings is as follows:
  // - players[0] can be matched with trainers[0] since 4 <= 8.
  // - players[1] can be matched with trainers[3] since 7 <= 8.
  // It can be proven that 2 is the maximum number of matchings that can be formed.
  // Example 2:
  //
  // Input: players = [1,1,1], trainers = [10]
  // Output: 1
  // Explanation:
  // The trainer can be matched with any of the 3 players.
  // Each player can only be matched with one trainer, so the maximum answer is 1.
  //
  printf ("\n\n");

  Result = matchPlayersAndTrainers (Players1, sizeof (Players1) / sizeof (int), Trainer1, sizeof (Trainer1) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 2, Result);
  }

  Result = matchPlayersAndTrainers (Players2, sizeof (Players2) / sizeof (int), Trainer2, sizeof (Trainer2) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 1, Result);
  }

  return 0;
}
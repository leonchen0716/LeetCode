#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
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

//
// Quick sort for dobule pointer example
//
int cmp(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return B[0] - A[0];
 }
 return A[1] - B[1];
}

//
// You are given an array of people, people, which are the attributes of some people in a
// queue (not necessarily in order). Each people[i] = [hi, ki] represents the ith person
// of height hi with exactly ki other people in front who have a height greater than or
// equal to hi.
//
// Reconstruct and return the queue that is represented by the input array people.
// The returned queue should be formatted as an array queue, where queue[j] = [hj, kj]
// is the attributes of the jth person in the queue (queue[0] is the person
// at the front of the queue).
//
// Runtime: 79 ms
// Memory Usage: 10.4 MB
//
int** reconstructQueue(int** people, int peopleSize, int* peopleColSize, int* returnSize, int** returnColumnSizes){
  int  End;
  int  Start;
  int  Index;
  int  Cnt;
  int  Temp[2];

  //  [[7,0], [4,4], [7,1], [5,0], [6,1], [5,2]]
  //  to
  //  [[7,0], [7,1], [6,1], [5,0], [5,2], [4,4]]
//  PrintTwoDimensionalArray (people, peopleSize, peopleColSize[0]);
  qsort(people, peopleSize, sizeof(int *), cmp);
//  PrintTwoDimensionalArray (people, peopleSize, peopleColSize[0]);
  //
  //[[7,0], [6,1], [7,1], [5,0], [5,2], [4,4]]
  //[[5,0], [7,0], [6,1], [7,1], [5,2], [4,4]]
  //[[5,0], [7,0], [5,2], [6,1], [7,1], [4,4]]
  //[[5,0], [7,0], [5,2], [6,1], [4,4], [7,1]]
  //
  for (End = 1; End < peopleSize; End++) {
    Cnt = 0;
    for (Start = 0; Start < End; Start++) {
      if (Cnt == people[End][1]) {
        Temp[0] = people[End][0];
        Temp[1] = people[End][1];
        for (Index = End - 1; Index >= Start; Index--) {
          people[Index + 1][0] = people[Index][0];
          people[Index + 1][1] = people[Index][1];
        }
        people[Start][0] = Temp[0];
        people[Start][1] = Temp[1];
        break;
      }
      Cnt++;
    }
  }
  *returnSize = peopleSize;
  *returnColumnSizes = malloc (peopleSize * sizeof (int));
  for (Index = 0; Index < peopleSize; Index++) {
    (*returnColumnSizes)[Index] = 2;
  }
  return people;
}
//
// Input: people = [[7,0],[4,4],[7,1],[5,0],[6,1],[5,2]]
// Output: [[5,0],[7,0],[5,2],[6,1],[4,4],[7,1]]
// Explanation:
// Person 0 has height 5 with no other people taller or the same height in front.
// Person 1 has height 7 with no other people taller or the same height in front.
// Person 2 has height 5 with two persons taller or the same height in front, which is person 0 and 1.
// Person 3 has height 6 with one person taller or the same height in front, which is person 1.
// Person 4 has height 4 with four people taller or the same height in front, which are people 0, 1, 2, and 3.
// Person 5 has height 7 with one person taller or the same height in front, which is person 1.
// Hence [[5,0],[7,0],[5,2],[6,1],[4,4],[7,1]] is the reconstructed queue.
// Example 2:
//
// Input: people = [[6,0],[5,0],[4,0],[3,2],[2,2],[1,4]]
// Output: [[4,0],[5,0],[2,2],[3,2],[1,4],[6,0]]
//
void
main (
  void
  )
{
  int Matrix1Temp[6][2] = {{7,0}, {4,4}, {7,1}, {5,0}, {6,1}, {5,2}};
  int **Matrix1;
  int Matrix2Temp[6][2] = {{6,0}, {5,0}, {4,0}, {3,2}, {2,2}, {1,4}};
  int **Matrix2;
  int Index;
  int ColSize;
  int RetSize;
  int *RetColSize;
  int **RetBuffer;

  Matrix1 = (int **)malloc (6 * sizeof (int *));
  for (Index = 0; Index < 6; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  RetBuffer = reconstructQueue (Matrix1, 6, &ColSize, &RetSize, &RetColSize);

  PrintTwoDimensionalArray (RetBuffer, RetSize,2);

  Matrix2 = (int **)malloc (6 * sizeof (int *));
  for (Index = 0; Index < 6; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  RetBuffer = reconstructQueue (Matrix2, 6, &ColSize, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (RetBuffer, RetSize,2);
}
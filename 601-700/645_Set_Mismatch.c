#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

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
// You have a set of integers s, which originally contains all the numbers
// from 1 to n. Unfortunately, due to some error, one of the numbers in s got
// duplicated to another number in the set, which results in repetition of one
// number and loss of another number.
//
// You are given an integer array nums representing the data status of this set
// after the error.
//
// Find the number that occurs twice and the number that is missing and return
// them in the form of an array.
//
// Runtime: 38 ms
// Memory Usage: 7.6 MB
//
int* findErrorNums(int* nums, int numsSize, int* returnSize){
  int   *Ret;
  char  *Record;
  int   Index;

  Ret = malloc (2 * sizeof (int));
  Record = calloc (((numsSize + sizeof (int) - 1) / sizeof (int) + 1), sizeof (int));

  *returnSize = 2;
  for (Index = 0; Index < numsSize; Index++) {
    Record[nums[Index]]++;
  }
  for (Index = 1; Index <= numsSize; Index++) {
    if (Record[Index] == 1) {
      continue;
    }

    if (Record[Index] == 2) {
      Ret[0] = Index;
    } else {
      Ret[1] = Index;
    }
  }
  free (Record);
  return Ret;
}
//
//Example 1:
//
//Input: nums = [1,2,2,4]
//Output: [2,3]
//Example 2:
//
//Input: nums = [1,1]
//Output: [1,2]
//
void
main (
  void
  )
{
  int  Nums1[4] = {1,2,2,4};
  int  Nums2[2] = {1,1};
  int  *Buf;
  int  Col;
  int  Nums3[6] = {6,5,4,4,3,1};

  Buf = findErrorNums (Nums1, 4, &Col);
  PrintArray (Buf, Col);
  Buf = findErrorNums (Nums2, 2, &Col);
  PrintArray (Buf, Col);
  Buf = findErrorNums (Nums3, 6, &Col);
  PrintArray (Buf, Col);
}


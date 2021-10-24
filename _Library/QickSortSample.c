#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SWAP(x,y) {int t; t = x; x = y; y = t;}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
int Partition (int *Nums, int Left, int Right) {

  int  Pivot;
  int  Index;
  int  PIndex;

  Pivot = Nums[Right];
  PIndex = Left;

  for (Index = Left; Index < Right; Index++) {
    if (Nums[Index] < Pivot) {
      SWAP (Nums[Index], Nums[PIndex]);
      PIndex++;
    }
  }
  SWAP (Nums[PIndex], Nums[Right]);
  return PIndex;
}

void MyQuickSort (int *Nums, int Left, int Right) {
  int  Pivot;

  if (Left >= Right) {
    return;
  }
  Pivot = Partition (Nums, Left, Right);
  MyQuickSort (Nums, Left, Pivot - 1);
  MyQuickSort (Nums, Pivot + 1, Right);
}

int
Partition2 (
  int     *Number,
  int     Left,
  int     Right
  )
{
  int LeftIndex;
  int RightIndex;
  int Pivot;

  Pivot = Number[Left];
  LeftIndex = Left + 1;
  RightIndex = Right;

  while (1) {
    while (LeftIndex <= Right) {
      if (Number[LeftIndex] > Pivot) {
        break;
      }
      LeftIndex++;
    }
    while (RightIndex > Left) {
      if (Number[RightIndex] < Pivot) {
        break;
      }
      RightIndex--;
    }
    if (RightIndex < LeftIndex) {
      break;
    }
    SWAP (Number[LeftIndex], Number[RightIndex]);
  }
  SWAP (Number[Left], Number[RightIndex]);
  return RightIndex;
}


int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


void
main (
  void
  )
{
  int Buffer [] = {5,4,3,2,1}

  //
  // Ascending sort to {1,2,3,4,5}
  //
  qsort(Buffer, sizeof (Buffer) / sizeof (int), sizeof(int), cmp);
}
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
  int  Pivot;
  int  Start;

  Pivot = Nums[Left];
  Start = Left;
  Left++;
  while(true) {
    while (Left <= Right && Nums[Left] <= Pivot) {
      Left++;
    }
    while (Left <= Right && Nums[Right] >= Pivot) {
      Right--;
    }
    if (Left > Right) {
      break;
    }
    SWAP (Nums[Left], Nums[Right]);
  }
  SWAP (Nums[Start], Nums[Right]);
  return Right;
}



//
//
// This is the better partition function. It can
// handle many duplciate numbers in the arrary very well.
//
int Partition4 (int* Nums, int Left, int Right) {

  int LIndex = Left;
  int RIndex = Right + 1;
  while(true) {
    while(LIndex < Right && Nums[++LIndex] < Nums[Left]);
    while(RIndex > Left && Nums[Left] < Nums[--RIndex]);
    if(LIndex >= RIndex) {
      break;
    }
    SWAP (Nums[LIndex], Nums[RIndex]);
  }
  SWAP (Nums[Left], Nums[RIndex]);
  return RIndex;
}

//
// partition method to get the pivot from middle of the array
//
//
int Partition5 (int* Nums, int Left, int Right) {
  int Pivot;
  int End;

  Pivot = Nums[(Left + Right) / 2];
  SWAP (Nums[(Left + Right) / 2], Nums[Right]);
  End = Right;
  Right--;

  while (Left <= Right) {
    if (Nums[Left] <= Pivot) {
      Left++;
    } else if (Nums[Right] > Pivot) {
      Right--;
    } else {
      SWAP (Nums[Left], Nums[Right]);
      Left++;
      Right--;
    }
  }
  SWAP (Nums[Left], Nums[End]);
  return Left;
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

//
// Quick sort for dobule pointer example
//
int cmp2(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return A[0] - B[0];
 }
 return B[1] - A[1];
}
//
// You are given a 2D array of integers envelopes where envelopes[i] = [wi, hi] represents the width and the height of an envelope.
//
// One envelope can fit into another if and only if both the width and height of one envelope are greater than the other envelope's width and height.
//
// Return the maximum number of envelopes you can Russian doll (i.e., put one inside the other).
//
// Note: You cannot rotate an envelope.
//
// Runtime: 24 ms
// Memory Usage: 8.4 MB
//
int maxEnvelopes(int** envelopes, int envelopesSize, int* envelopesColSize){
  int        *Record;
  int        Count;
  int        Index;
  int        Row;

  //
  // You can solve this problem in this way :
  //
  // let's suppose the values are given as...
  // [2,3]
  // [4,6]
  // [3,7]
  // [4,8]
  //
  // If we Sort this envelopes in a tricky way that Sort the envelopes according to width BUT when the values of height are same, we can sort it in reverse way like this :
  //
  // [2,3]
  // [3,7]
  // [4,8]
  // [4,6]
  //
  // Now just Do LIS on the all height values, you will get the answer
  //
  //
  //
  qsort(envelopes, envelopesSize, sizeof(int *), cmp2);

  Record = (int *)malloc (envelopesSize * sizeof (int));
  Record[0] = envelopes[0][1];
  Count = 1;
  for (Index = 1; Index < envelopesSize; Index++) {
    if (envelopes[Index][1] > Record[Count - 1]) {
      Record[Count++] = envelopes[Index][1];
    } else {
      UpdateRecord (Record, Count, envelopes[Index][1]);
    }
  }
  free (Record);
  return Count;
}
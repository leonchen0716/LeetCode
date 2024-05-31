#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

int
ValueToBuffer (int Value, char *Buffer) {
  int  Last;
  int  Left;
  int  Right;

  Last = 0;
  if (Value == 0) {
    Buffer[Last++] = '0';
  }
  while (Value != 0) {
    Buffer[Last++] = (Value % 10) + '0';
    Value /= 10;
  }
  Left = 0;
  Right = Last - 1;
  while (Right > Left) {
    SWAP (Buffer[Right], Buffer[Left]);
    Right--;
    Left++;
  }
  Buffer[Last] = 0;
  return Last;
}

void
CombineBuffer (char *BufferCombine, char *BufferA, char *BufferB)
{
  int  Offset;
  int  Index;

  Offset = 0;
  Index = 0;
  while (BufferA[Index] != 0) {
    BufferCombine[Offset++] = BufferA[Index++];
  }
  Index = 0;
  while (BufferB[Index] != 0) {
    BufferCombine[Offset++] = BufferB[Index++];
  }
}


int cmp(const void *a, const void *b)
{
  int ValueA;
  int ValueB;
  char BufferA[12] = {0};
  char BufferB[12] = {0};
  char BufferFromA[24] = {0};
  char BufferFromB[24] = {0};
  int Index;
  int Offset;

  ValueA = *((int *)a);
  ValueB = *((int *)b);
  ValueToBuffer (ValueA, BufferA);
  ValueToBuffer (ValueB, BufferB);
  CombineBuffer (BufferFromA, BufferA, BufferB);
  CombineBuffer (BufferFromB, BufferB, BufferA);
  for (Index = 0; BufferFromA[Index] != 0; Index++) {
    if (BufferFromA[Index] != BufferFromB[Index]) {
      return BufferFromB[Index] - BufferFromA[Index];
    }
  }
  return 0;
}

//
// Given a list of non-negative integers nums, arrange them such that they form the largest number and return it.
//
// Since the result may be very large, so you need to return a string instead of an integer.
//
//
//
// Example 1:
//
// Input: nums = [10,2]
// Output: "210"
// Example 2:
//
// Input: nums = [3,30,34,5,9]
// Output: "9534330"
//
// Runtime 3 ms
// Beats 89.93% of users with C
// Memory 5.68 MB
// Beats 89.93% of users with C
//
char* largestNumber(int* nums, int numsSize) {
  char  *Buffer;
  int   Index;
  int   Value;
  int   End;
  int   AddChar;

  qsort(nums, numsSize, sizeof(int), cmp);
  Buffer = calloc ((numsSize * 12 + 1), 1);
  End = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Value = nums[Index];
    AddChar = ValueToBuffer (Value, Buffer + End);
    End += AddChar;
  }
  Buffer[End] = 0;
  //
  // Make the "00" result to "0"
  //
  if (Buffer[0] == '0') {
    Buffer[1] = 0;
  }
  return Buffer;
}

void
main (
  void
  )
{
  int Nums1[2] = {10,2};
  int Nums2[5] = {3,30,34,5,9};
  int Nums3[2] = {34323,3432};
  int Nums4[10]= {1,2,3,4,5,6,7,8,9,0};
  int Nums5[4] = {9, 0, 3, 5};
  int Nums6[2] = {0, 9};
  int Nums7[2] = {0, 0};

  printf ("%s\n", largestNumber (Nums1, 2));
  printf ("%s\n", largestNumber (Nums2, 5));
  printf ("%s\n", largestNumber (Nums3, 2));
  printf ("%s\n", largestNumber (Nums4, 10));
  printf ("%s\n", largestNumber (Nums5, 4));
  printf ("%s\n", largestNumber (Nums6, 2));
  printf ("%s\n", largestNumber (Nums7, 2));
}

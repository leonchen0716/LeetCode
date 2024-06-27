#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define SWAP(x,y) {int t; t = x; x = y; y = t;}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
int Partition (int* Nums, int Left, int Right) {
  int  Pivot;
  int  Start;

  //
  // Runtime: 53 ms
  // Memory Usage: 6.5 MB
  //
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

int Partition2 (int *Nums, int Left, int Right) {

  int  Pivot;
  int  Index;
  int  PIndex;
  //
  // Runtime: 94 ms
  // Memory Usage: 6.5 MB
  //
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

int Partition3 (int* Nums, int Left, int Right) {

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

int Partition4 (int* Nums, int Left, int Right) {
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

int Partition5 (int* Nums, int Left, int Right) {
  int Pivot;
  int Start;

  Pivot = Nums[Left];
  Start = Left;
  Left++;

  while (true) {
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
//
// In 3 Way QuickSort, an array arr[l..r] is divided in 3 parts:
// a) arr[l..i] elements less than pivot.
// b) arr[i+1..j-1] elements equal to pivot.
// c) arr[j..r] elements greater than pivot.
//
void Partition6 (int* Nums, int Left, int Right, int *MidStart, int *MinEnd) {
  int Pivot;
  int Start;
  int End;
  int LPivot;
  int RPivot;
  int Index;
  int ArrayStart;
  int ArraySize;

  ArrayStart = Left;
  ArraySize  = Right - Left + 1;

//  printf ("ArrayStart is %d and ArraySize is %d\n", ArrayStart, ArraySize);


  Pivot = Nums[Left];
  Start = Left;
  End   = Right;
  Left++;
  LPivot = Left;
  RPivot = Right;

//  PrintArray (Nums + ArrayStart, ArraySize);
  while (true) {
    while (Left <= Right && Nums[Left] < Pivot) {
      Left++;
    }
    while (Left < Right && Nums[Right] > Pivot) {
      Right--;
    }
    if (Left >= Right) {
      break;
    }
//    PrintArray (Nums + ArrayStart, ArraySize);
//    printf ("Swap Index %d and %d \n", Left, Right);
//    PrintArray (Nums + ArrayStart, ArraySize);
    SWAP (Nums[Left], Nums[Right]);
    //
    // move value same with Pivot to left side.
    //
    if (Nums[Left] == Pivot) {
       SWAP (Nums[Left], Nums[LPivot]);
       LPivot++;
       Left++;
    }
    //
    // move value same with Pivot to Right side.
    //
    if (Nums[Right] == Pivot) {
       SWAP (Nums[Right], Nums[RPivot]);
       RPivot--;
       if (Left < Right) {
         Right--;
       }
    }
  }
//  PrintArray (Nums + ArrayStart, ArraySize);
//  printf ("Left is %d, LPivot is %d, Right is %d and RPivot is %d\n", Left, LPivot, Right, RPivot);
  //
  // Move items which value is same with Pivot value from left side to the middle of array.
  //
  Left--;
  for (Index = Start; Index < LPivot; Index++) {
//    printf ("(Left) Swap Index %d and %d\n", Index, Left);
    SWAP (Nums[Index], Nums[Left]);
    Left--;
  }
  //
  // Move items which value is same with Pivot value from right side to the middle of array.
  //
  for (Index = End; Index > RPivot; Index--) {
//    printf ("(Right) Swap Index %d and %d\n", Index, Right);
    SWAP (Nums[Index], Nums[Right]);
    Right++;
  }
  *MidStart = Left + 1;
  *MinEnd   = Right - 1;
//  printf ("MidStart is %d and MinEnd is %d\n", *MidStart, *MinEnd);
//  PrintArray (Nums + ArrayStart, ArraySize);
}

void randomize ( int *arr, int n )
{
    // Use a different seed value so that we don't get same
    // result each time we run this program
    srand ( time(NULL) );

    // Start from the last element and swap one by one. We don't
    // need to run for the first element that's why i > 0
    for (int i = n-1; i > 0; i--)
    {
        // Pick a random index from 0 to i
        int j = rand() % (i+1);

        // Swap arr[i] with the element at random index
        SWAP(arr[i], arr[j]);
    }
}

//
// Given an integer array nums and an integer k, return
// the kth largest element in the array.
//
// Note that it is the kth largest element in the sorted
// order, not the kth distinct element.
//
// Input: nums = [3,2,1,5,6,4], k = 2
// Output: 5
//
// Input: nums = [3,2,3,1,2,4,5,5,6], k = 4
// Output: 4
//
// Runtime: 12 ms
// Memory Usage: 6.5 MB
//
int findKthLargest(int* nums, int numsSize, int k){
#if 0
  //
  // Just using quick sort to sort the array and pick the numsSize - k as the solution.
  //
  randomize (nums, numsSize);

  qsort(nums, numsSize, sizeof(int), cmp);

  return nums[numsSize - k];
#endif
#if 0

  //
  // Runtime: 53 ms
  // Memory Usage: 6.4 MB
  //
  int  Pos;
  int  Current;
  int  Left;
  int  Right;

  //
  // Using randomize or not to test again. Using Partition as example.
  // Runtime: 53 ms  <----- Not call randomize
  // Runtime: 15 ms  <----- call randomize
  // Randomize is very helpful for the quick select algorithm.
  //
//  randomize (nums, numsSize);
  //
  // Using partition function in quick sort to make the time comlexity is O(n).
  // The strange part is the performance of this method is worse the using qsort
  // directly. The main reason should be our partition method is too bad.
  // Implement two different partition method and it really very different.
  //
  Pos = numsSize - k;
  Left = 0;
  Right = numsSize - 1;
  while(Left < Right) {
    Current = Partition4 (nums, Left, Right);
    if(Current < Pos) {
      Left = Current + 1;
    } else if (Current > Pos){
      Right = Current - 1;
    } else {
      break;
    }
  }
  return nums[Pos];
#endif
  //
  //  Runtime 86 ms
  //  Beats 53.71%
  //
  //  Memory 11.80 MB
  //  Beats 66.24%
  //
  int  Pos;
  int  MidStart;
  int  MidEnd;
  int  Left;
  int  Right;

  //
  // Using 3-way partition to resovle duplicated items problem.
  //
  Pos = numsSize - k;
  Left = 0;
  Right = numsSize - 1;
  while(Left < Right) {
//    printf ("Using Left %d and Right %d calls Partition ()\n", Left, Right);
    Partition6 (nums, Left, Right, &MidStart, &MidEnd);
    if(MidStart > Pos) {
      Right = MidStart - 1;
    } else if (MidEnd < Pos){
      Left = MidEnd + 1;
    } else {
      break;
    }
  }
  return nums[Pos];

}

//
// Using qsort -> 13ms.
// Using quick select -> 53 ms
// It is a bit strange that the quick select should be better than qsort.
// looks like it depends on input test case.
// Adding radmoize function to input array data.....
//
// randomize () + qsort ()      --> 22ms
// randomize () + quick select  --> 15ms.
//
// Conclusion: quick select is faster than qsort. However, most handmade
// input data will cause different result.
//

//
// Compare 3 different partition method performance.
// Also add the case to use randomize or not.
//
// Partition  (): 53 ms without calling randomize.
//                15 ms with    calling randomize.
// Partition2 (): 94 ms without calling randomize.
//                22 ms with    calling randomize.
// Partition3 (): 37 ms without calling randomize.
//                10 ms with    calling randomize.
// Partitoin4 (): 4 ms  without calling randomize.
//                (Get Pivot from middle of array).
//
// Conclusion: Partition3 method is better than others.
//             not matter using randomize or not.
//
int
main (
  void
  )
{
 int num1s[6] = {3,2,1,5,6,4};
 int num2s[9] = {3,2,3,1,2,4,5,5,6};
 int num3s[9] = {3,3,3,3,3,3,3,3,3};

  printf ("the 2th largest number is %d\n", findKthLargest (num1s, 6, 2));
  printf ("The 4th largest number is %d\n", findKthLargest (num2s, 9, 4));
  printf ("The first largest number is %d\n", findKthLargest (num3s, 9, 1));
}
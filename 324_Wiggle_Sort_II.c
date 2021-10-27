#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#if 0
//
// O (n) Time and O (n) space solution.
//
// Partition 4
// Runtime: 135 ms
// Memory Usage: 12.7 MB
//
// Partition 5.
// Runtime: 148 ms
// Memory Usage: 12.8 MB
//
#define SWAP(x,y) {int t; t = x; x = y; y = t;}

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

int findKthLargest(int* nums, int numsSize, int k){
  int  Pos;
  int  Current;
  int  Left;
  int  Right;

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
}


void wiggleSort(int* nums, int numsSize){
  int   Median;
  int   Low;
  int   Mid;
  int   High;
  int   *Temp;
  int   Index;
  int   Left;
  int   Right;



  Median = findKthLargest (nums, numsSize, (numsSize + 1) / 2);
  Temp = (int *)malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    Temp[Index] = nums[Index];
  }

  Low  = 0;
  Mid  = 0;
  High = numsSize - 1;
  while (Mid <= High) {
    if (Temp[Mid] < Median) {
      SWAP (Temp[Low], Temp[Mid]);
      Low++;
      Mid++;
    } else if (Temp[Mid] == Median) {
      Mid++;
    } else {
      SWAP (Temp[High], Temp[Mid]);
      High--;
    }
  }

  Right = numsSize;
  Left = (numsSize + 1) / 2;
  for (Index = 0; Index < numsSize; Index++) {
    if (Index & 1) {
      nums[Index] = Temp[--Right];
    } else {
      nums[Index] = Temp[--Left];
    }
  }
  free (Temp);
}
#endif

#if 0

#define SWAP(x,y) {int t; t = x; x = y; y = t;}
//
// O (n) Time and O (1) space solution.
//
// Partition 4
// Runtime: 144 ms
// Memory Usage: 12.3 MB
//
// Runtime: 148 ms
// Memory Usage: 12.6 MB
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

int findKthLargest(int* nums, int numsSize, int k){
  int  Pos;
  int  Current;
  int  Left;
  int  Right;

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
}

int A(int i, int n) {
    return (2 * i + 1) % (n | 1);
}

void wiggleSort(int* nums, int numsSize){
  int   Median;
  int   Low;
  int   Mid;
  int   High;


  Median = findKthLargest (nums, numsSize, (numsSize + 1) / 2);

  Low  = 0;
  Mid  = 0;
  High = numsSize - 1;
  while (Mid <= High) {
    if (nums[A (Mid, numsSize)] > Median) {
      SWAP (nums[A (Low, numsSize)], nums[A (Mid, numsSize)]);
      Low++;
      Mid++;
    } else if (nums[A (Mid, numsSize)] == Median) {
      Mid++;
    } else {
      SWAP (nums[A (High, numsSize)], nums[A (Mid, numsSize)]);
      High--;
    }
  }
}

#endif



int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given an integer array nums, reorder it such that nums[0] < nums[1] > nums[2] < nums[3]....
//
// You may assume the input array always has a valid answer.
//
// Input: nums = [1,5,1,1,6,4]
// Output: [1,6,1,5,1,4]
// Explanation: [1,4,1,5,1,6] is also accepted.
//
// Input: nums = [1,3,2,2,3,1]
// Output: [2,3,1,3,1,2]
//
// 1 <= nums.length <= 5 * 104
// 0 <= nums[i] <= 5000
// It is guaranteed that there will be an answer for the given input nums.
//
//
// Follow Up: Can you do it in O(n) time and/or in-place with O(1) extra space?
//
// Runtime: 95 ms
// Memory Usage: 13.1 MB
//
void wiggleSort(int* nums, int numsSize){
  //
  // No idea to use O(n) time and O(1) space to implement the solution.
  // The best way that I can think is using qsort to sort the array.
  // and then using a temp array to insert the array ((n + 1) / 2 -1, n - 1, (n + 1) / 2 - 2,  n - 2....)
  //
  // Finally, I refer to Leetcode and find the solutoin for O(n) time, O(n) space solution and
  // O(n) time and O(1) solutiton.
  // Please refer to
  // https://leetcode.com/problems/wiggle-sort-ii/discuss/77682/Step-by-step-explanation-of-index-mapping-in-Java
  // https://leetcode.com/problems/wiggle-sort-ii/discuss/77684/Summary-of-the-various-solutions-to-Wiggle-Sort-for-your-reference
  // But the performance is worse than qsort version. Assume the reason should be the input data for test case isn't large enough.
  // All of different solutions are above.
  // The solution need use the solution from two old solutions:
  // 1. 75_Sort_Colors.c
  // 2. 215_Kth_Largest_Element_in_an_Array.c
  //
  int   *Temp;
  int   Index;
  int   Left;
  int   Right;

  Temp = (int *)malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    Temp[Index] = nums[Index];
  }
  qsort(Temp, numsSize, sizeof(int), cmp);

  Right = numsSize;
  Left = (numsSize + 1) / 2;
  for (Index = 0; Index < numsSize; Index++) {
    if (Index & 1) {
      nums[Index] = Temp[--Right];
    } else {
      nums[Index] = Temp[--Left];
    }
  }
  free (Temp);
}

int
main (
  void
  )
{

  int Nums1[6] = {1,5,1,1,6,4};
  int Nums2[6] = {1,3,2,2,3,1};
  int Nums3[7] = {1,3,2,2,3,1,4};

  PrintArray (Nums1, 6);
  wiggleSort (Nums1, 6);
  PrintArray (Nums1, 6);

  PrintArray (Nums2, 6);
  wiggleSort (Nums2, 6);
  PrintArray (Nums2, 6);

  PrintArray (Nums3, 7);
  wiggleSort (Nums3, 7);
  PrintArray (Nums3, 7);

}









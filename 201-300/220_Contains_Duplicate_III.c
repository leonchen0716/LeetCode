#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  long long   Value;
  int         Index;
} DATA;

void PrintArray (DATA *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld   %3d\n", matrix[Row].Value, matrix[Row].Index);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
  DATA  *A;
  DATA  *B;

  A = (DATA *)a;
  B = (DATA *)b;
  if (A->Value == B->Value) {
    return A->Index - B->Index;
  }
  if (A->Value > B->Value) {
    return 1;
  }
  return -1;
}

//
// Given an integer array nums and an integer k, return true if there are two distinct indices
// i and j in the array such that nums[i] == nums[j] and abs(i - j) <= k.
//
// Input: nums = [1,2,3,1], k = 3
// Output: true
//
// Input: nums = [1,0,1,1], k = 1
// Output: true
//
// Input: nums = [1,2,3,1,2,3], k = 2
// Output: false
//
// Runtime: 23 ms
// Memory Usage: 9.4 MB
//
bool containsNearbyAlmostDuplicate(int* nums, int numsSize, int k, int t){
  int         Index;
  DATA        *SortedNums;
  bool        Found;
  int         Count;
  int         Diff;
  long long   tLong;
  int         StartIndex;

  //
  // Define an array has value and Index member and then using
  // quick sort according to value. if value is same than according
  // to Index. And then we can compare them. if finding same value,
  // we can calculate teh distance according to the difference between
  // Index;
  //
  if (numsSize < 2) {
    return false;
  }
  if (k == 0) {
    return false;
  }
  tLong  = t;
  SortedNums = (DATA *)malloc (numsSize * sizeof (DATA));
  for (Index = 0; Index < numsSize; Index++) {
    SortedNums[Index].Value = nums[Index];
    SortedNums[Index].Index = Index;
  }
  qsort(SortedNums, numsSize, sizeof(DATA), cmp);
  Found = false;
  for (Index = 0; Index < numsSize - 1; Index++) {
//    if (SortedNums[Index].Value == SortedNums[Index + 1].Value) {
//      if (SortedNums[Index + 1].Index - SortedNums[Index].Index <= k) {
//        Found = true;
//        break;
//      }
    if (SortedNums[Index + 1].Value - SortedNums[Index].Value <= tLong) {
      for (StartIndex = Index; StartIndex < numsSize - 1 && SortedNums[StartIndex + 1].Value - SortedNums[Index].Value <= tLong; StartIndex++) {
        //
        // NOTE: not only need check teh adjacent member, also need check all of the members which difference is smaller than
        //       the input t.
        //
        if (SortedNums[StartIndex + 1].Index > SortedNums[Index].Index) {
          Diff = SortedNums[StartIndex + 1].Index - SortedNums[Index].Index;
        } else {
          Diff = SortedNums[Index].Index - SortedNums[StartIndex + 1].Index;
        }
        if (Diff <= k) {
          Found = true;
          break;
        }
      }
      if (Found) {
        break;
      }
    }
  }
  free (SortedNums);
  return Found;
}

int
main (
  void
  )
{
  int  num1s[4] = {1,2,3,1};
  int  num2s[4] = {1,0,1,1};
  int  num3s[6] = {1,5,9,1,5,9};
  int  num4s[6] = {9,1,12,25,18,73};
  int  num5s[2] = {-2147483648,2147483647};
  int  num6s[4] = {1,3,6,2};
  int  num7s[8] = {3, 111,4,222,333,444, 555, 3};


  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num1s, 4, 3, 0)); // true
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num2s, 4, 1, 2)); // true
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num3s, 6, 2, 3)); // false
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num4s, 6, 1, 4)); // false
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num5s, 2, 1, 1)); // false
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num6s, 4, 1, 2)); // true
  printf ("Contain duplciate? %d\n", containsNearbyAlmostDuplicate (num7s, 8, 2, 3)); // true
  return 0;
}




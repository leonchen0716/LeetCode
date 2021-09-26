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

void Reverse (int* nums, int numsSize) {
  int  Left;
  int  Right;

  Left  = 0;
  Right = numsSize - 1;
  while (Left < Right) {
    SWAP (nums[Left], nums[Right]);
    Left++;
    Right--;
  }
}
//
// Given an array, rotate the array to the right by k steps, where k is non-negative.
//
// Input: nums = [1,2,3,4,5,6,7], k = 3
// Output: [5,6,7,1,2,3,4]
// Explanation:
// rotate 1 steps to the right: [7,1,2,3,4,5,6]
// rotate 2 steps to the right: [6,7,1,2,3,4,5]
// rotate 3 steps to the right: [5,6,7,1,2,3,4]
//
// Input: nums = [-1,-100,3,99], k = 2
// Output: [3,99,-1,-100]
// Explanation:
// rotate 1 steps to the right: [99,-1,-100,3]
// rotate 2 steps to the right: [3,99,-1,-100]
//
// Runtime: 100 ms
// Memory Usage: 22.2 MB
//
//
// Use the three reverse algorithm to resolve this issue.
// 1. reverse first part.
// 2. reverse second part.
// 3. reverse whole part.
// Ex: 1, 2, 3, 4, 5, 6, 7 and left rotate 4 (is right rotate 3).
//
// 1. reverse first part.
//    4, 3, 2, 1, 5, 6, 7
// 2. reverse second part
//    4, 3, 2, 1, 7, 6, 5
// 3. revers the whole part.
//    5, 6, 7, 1, 2, 3, 4
//
// Runtime: 100 ms
// Memory Usage: 22.2 MB
//
void rotate(int* nums, int numsSize, int k){
#if 0
  //
  // Runtime: 100 ms
  // Memory Usage: 22.2 MB
  //
  int  RotateCount;

  if (numsSize == 1) {
    return;
  }
  RotateCount = numsSize - (k % numsSize);
  if (RotateCount == numsSize) {
    return;
  }
  Reverse (nums,               RotateCount);
  Reverse (nums + RotateCount, numsSize - RotateCount);
  Reverse (nums,               numsSize);
#endif
#if 0

  //
  // Runtime: 112 ms
  // Memory Usage: 22.3 MB
  //
  //  Ex1:
  //  1, 2, 3, 4, 5, 6, 7. n is 7 and K is 3. will be 5, 6, 7, 1, 2, 3, 4
  //  After first loop, it will  be 5, 6, 7, 4, 1, 2, 3.
  //  After second loop, it will be 5, 6, 7, 1, 2, 3, 4.
  //  After this loop, the question will be rotate a array has 1 element 3 times.
  //  Ex2:
  //  1, 2, 3, 4, 5, 6, 7, 8. n is 8 and K is 3. will be  6, 7, 8 1, 2, 3, 4, 5
  //  After first loop, it will be 6, 7, 8, 4, 5, 1, 2, 3. we already finish first 3 items.
  //  For second loop,
  //  We want to handle the case 4, 5, 1, 2, 3  n is 5 and K is 3.
  //  it will be 1, 2, 3, 5, 4. The total array is 6, 7, 8, 1, 2, 3, 5, 4.
  //  And now, we finish the 6, 7, 8, 1, 2, 3 part.
  //  For third loop,
  //  We want to handle the case 5, 4.  n is 2 and K is 3.  same with n is 2 and K is 1.
  //  it will be 4, 5. The total array is 6, 7, 8, 1, 2, 3, 4, 5.
  //
  //  Determine need foruth loop?
  //  n is 1 and K is 1. Quit the loop.
  //
  //  Conclusion: every loop should be a new question and we should reconsider the value of K.
  //              if K is larger than n, the K value will be changed by K = K % n.
  //              n = 7 K = 3 and 10 are the same because we know n = k will not change anything.
  //
  //

  int  RotateCount;
  int  Remainingcount;
  int  Index;

  if (numsSize == 1) {
    return;
  }
  RotateCount = k;
  Remainingcount = numsSize;
  for ( ; RotateCount %= Remainingcount; Remainingcount -= RotateCount) {
    for (Index = 0; Index < RotateCount; Index++) {
      SWAP (nums[Index + numsSize - Remainingcount], nums[numsSize - RotateCount + Index]);
    }
  }
#endif

  //
  // My first idea, but failed at the start. (Note: I use left shift so new covert right shift to left)
  // Finally, using divided and conquer algorithm (recursion version) to achieve my first idea.
  //
  // Runtime: 104 ms
  // Memory Usage: 22 MB
  //
  int  RotateCount;
  int  Index;
  int  Right;
  if (numsSize <= 1) {
    return;
  }
  RotateCount = numsSize - (k % numsSize);
  if (RotateCount == numsSize) {
    return;
  }
  Right = RotateCount;
  for (Index = 0; Index < numsSize - 1; Index++) {
    SWAP (nums[Index], nums[Right]);
    Right++;
    if (Right > numsSize - 1) {
      rotate (&nums[Index + 1], numsSize - Index - 1, numsSize - RotateCount);
      return;
    }
  }



}


int
main (
  void
  )
{

  int  prices1[7] = {1,2,3,4,5,6,7};
  int  prices2[11] = {1,2,3,4,5,6,7,8,9,10,11};

  int  prices3[6] = {1,2,3,4,5,6};

  PrintArray (prices1, sizeof(prices1)/ sizeof(int));
  rotate (prices1, 7, 10);
  PrintArray (prices1, sizeof(prices1)/ sizeof(int));

  PrintArray (prices2, sizeof(prices2)/ sizeof(int));
  rotate (prices2, 11, 4);
  PrintArray (prices2, sizeof(prices2)/ sizeof(int));

  PrintArray (prices3, sizeof(prices3)/ sizeof(int));
  rotate (prices3, 6, 4);
  PrintArray (prices3, sizeof(prices3)/ sizeof(int));
}
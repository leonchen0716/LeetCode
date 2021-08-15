#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// Using a memory to store the flag. But it need spend very much memory and
// set memory to zeor will spend much time.
//
int firstMissingPositive2(int* nums, int numsSize){
  bool *Buffer;
  int  Index;

  Buffer = (bool *)malloc (numsSize * sizeof (bool));
  memset (Buffer, 0, numsSize * sizeof (bool));

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] > 0 && nums[Index] <= numsSize) {
      Buffer[nums[Index] - 1] = true;
    }
  }

  for (Index = 0; Index < numsSize; Index++) {
    if (!Buffer[Index]){
      break;
    }
  }
  free (Buffer);
  return Index + 1;
}

void swap(int *a,int *b){
    int temp;
    temp=*a;
    *a=*b;
    *b=temp;
}
//
// Is possible to modify the input data and use the input data to check it?
// I think we can do it. Although it is not a good practice, we need improve performance and don't
// input data now.
// 1. don't care the value which are negative, 0 or is larger than numsSize.
// 2. Put the value between 1 ~ numsSize to corresponing index + 1.
// 3. The first data in the array which value is same with Index + 1 is value we want to find.
//
int firstMissingPositive(int* nums, int numsSize){
  for(int i=0;i<numsSize;i++){
    //
    // continue to put the data to crrect index until the value isn't
    // in the region or the data is correct.
    //
    while(nums[i]>=1 && nums[i]<=numsSize && nums[i]!=nums[nums[i]-1]){
      swap(&nums[i],&nums[nums[i]-1]);
    }
  }
  for(int i=0;i<numsSize;i++){
    if(nums[i]!=i+1){
      return i+1;
    }
  }
  return numsSize+1;
}

void
main (
  void
  )
{
  int Buffer1[] = {1,2,0};
  int Buffer2[] = {3,4,-1,1};
  int Buffer3[] = {7,8,9,11,12};

//  printf ("The first missing possitive is %d\n",  firstMissingPositive (Buffer1, sizeof (Buffer1) / sizeof (int)));
  printf ("The first missing possitive is %d\n",  firstMissingPositive (Buffer2, sizeof (Buffer2) / sizeof (int)));
//  printf ("The first missing possitive is %d\n",  firstMissingPositive (Buffer3, sizeof (Buffer3) / sizeof (int)));
}
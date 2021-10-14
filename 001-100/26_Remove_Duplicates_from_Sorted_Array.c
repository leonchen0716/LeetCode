#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int removeDuplicates(int* nums, int numsSize){
  int   Index;
  int   IndexFound;

  if (numsSize < 2) {
    return numsSize;
  }
  IndexFound = 0;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[IndexFound] != nums[Index]) {
      nums[++IndexFound] = nums[Index];
    }
  }
  return IndexFound + 1;
}
main (
  void
  )
{
  int  nums1[] = {1,1,2};
  int  nums2[] = {0,0,1,1,1,2,2,3,3,4};
  int  Index;
  int  Count;

  printf ("\nprint the nums1 array before remove....\n");
  Count = sizeof (nums1) /sizeof (int);
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums1[Index]);
  }
  Count = removeDuplicates (nums1, Count);
  printf ("\nprint the nums1 array after remove....\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums1[Index]);
  }

  printf ("\nprint the nums2 array before remove....\n");
  Count = sizeof (nums2) /sizeof (int);
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums2[Index]);
  }
  Count = removeDuplicates (nums2, Count);
  printf ("\nprint the nums1 array after remove....\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums2[Index]);
  }
}
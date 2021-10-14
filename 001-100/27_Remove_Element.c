#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int removeElement(int* nums, int numsSize, int val){
  int   Index;
  int   IndexFound;

  IndexFound = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (val != nums[Index]) {
      nums[IndexFound++] = nums[Index];
    }
  }
  return IndexFound;
}
main (
  void
  )
{
  int  nums1[] = {3,2,2,3};
  int  nums2[] = {0,1,2,2,3,0,4,2};
  int  Index;
  int  Count;

  printf ("\nprint the nums1 array before remove....\n");
  Count = sizeof (nums1) /sizeof (int);
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums1[Index]);
  }
  Count = removeElement (nums1, Count, 3);
  printf ("\nprint the nums1 array after remove....\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums1[Index]);
  }

  printf ("\nprint the nums2 array before remove....\n");
  Count = sizeof (nums2) /sizeof (int);
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums2[Index]);
  }
  Count = removeElement (nums2, Count, 2);
  printf ("\nprint the nums1 array after remove....\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("%d    ", nums2[Index]);
  }
}
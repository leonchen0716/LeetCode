#include <stdio.h>

int partitionDisjoint(int* nums, int numsSize){

  int   Index;
  int   *DpMin;
  int   *DpMax;

  if (numsSize < 2) {
    return 0;
  }
  DpMin = (int *)malloc (numsSize * sizeof (int));
  DpMax = (int *)malloc (numsSize * sizeof (int));
  DpMin[numsSize - 1] = nums[numsSize - 1];
  for (Index = numsSize - 2; Index >= 0; Index--) {
    if (nums[Index] < DpMin[Index + 1]) {
      DpMin[Index] = nums[Index];
    } else {
      DpMin[Index] = DpMin[Index + 1];
    }
  }

//  printf ("\nThe DpMin is :\n");
//  for (Index = 0; Index < numsSize; Index++) {
//    printf ("%d  ", DpMin[Index]);
//  }

  DpMax[0] = nums[0];
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] > DpMax[Index - 1]) {
      DpMax[Index] = nums[Index];
    } else {
      DpMax[Index] = DpMax[Index - 1];
    }
  }
//  printf ("\nThe DpMax is :\n");
//  for (Index = 0; Index < numsSize; Index++) {
//    printf ("%d  ", DpMax[Index]);
//  }
  for (Index = 0; Index < numsSize; Index++) {
    if (DpMax[Index] <= DpMin[Index + 1]) {
      free (DpMin);
      free (DpMax);
      return Index + 1;
    }
  }
  free (DpMin);
  free (DpMax);
  return 0;
}

main (
  void
  )
{
  int nums[]= {5,0,3,8,6};
  int nums2[]= {1,1,1,0,6,12};
  int nums3[]= {1,1};
  printf ("The value is %d\n", partitionDisjoint (nums, 5));
  printf ("The value is %d\n", partitionDisjoint (nums2, 6));
  printf ("The value is %d\n", partitionDisjoint (nums3, 2));
}
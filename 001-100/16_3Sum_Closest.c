#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}



int threeSumClosest(int* nums, int numsSize, int target){
  int   Index;
  int   IndexStart;
  int   IndexEnd;
  int   ClosetValue;
  int   Delta;
  int   TwoSum;
  int   MinDiff;
  int   Diff;

  if (numsSize < 3) {
    return 0;
  }
  qsort(nums, numsSize, sizeof(int), cmp);
  //
  // {-4, -1, 1, 2}
  //
  ClosetValue = nums[0] + nums[1] + nums[numsSize - 1];
  MinDiff = abs (ClosetValue - target);
  for (Index = 0; Index < numsSize - 2; Index++) {
    IndexStart = Index + 1;
    IndexEnd = numsSize - 1;
    Delta = target - nums[Index];
    while (IndexEnd > IndexStart) {
      TwoSum = nums[IndexStart] + nums[IndexEnd];
      Diff = TwoSum - Delta;
      if (abs (Diff) < MinDiff) {
        ClosetValue = nums[Index] + TwoSum;
        MinDiff = abs (Diff);
      }
      if (Diff < 0) {
        IndexStart++;
      } else if (Diff > 0) {
        IndexEnd--;
      } else {
        return target;
      }
    }
  }
  return ClosetValue;

}
main (
  void
  )
{
  int nums[] = {-1,2,1,-4};
  int nums2[] = {-1,2,1,-4,9 };

  printf ("The closest value  is %d  \n", threeSumClosest (nums, 4, 1));
  printf ("The closest value  is %d  \n", threeSumClosest (nums2, 5, 3));
}
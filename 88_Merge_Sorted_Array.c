#include <stdio.h>
#include <stdbool.h>

void merge(int* nums1, int nums1Size, int m, int* nums2, int nums2Size, int n){

  int Index1;
  int Index2;
  int Current;
  int TotalCount;

  if (n == 0) {
    return;
  }

  if (m == 0) {
    for (Index2 = 0; Index2 < n; Index2++) {
      nums1[Index2] = nums2[Index2];
    }
    return;
  }


  TotalCount = m + n;
  Index1 = m - 1;
  Index2 = n - 1;
  Current = TotalCount - 1;
  while (Current >= 0) {
    if (Index1 >= 0 && Index2 >= 0) {
      if (nums1[Index1] > nums2[Index2]) {
         nums1[Current--] = nums1[Index1--];
      } else {
        nums1[Current--] = nums2[Index2--];
      }
    } else if (Index1 >= 0) {
      nums1[Current--] = nums1[Index1--];
    } else  {
      nums1[Current--] = nums2[Index2--];
    }
  }
}


main (
  void
  )
{
  int  num1[6] = {1, 2, 3};
  int  num2[3] = {2, 5, 6};
  int  Index;

  printf ("\n");
  for (Index = 0; Index < 6; Index++) {
    printf (" %d\n",  num1[Index]);
  }
  printf ("\n");

  merge (num1, 6, 2, num2, 3, 2);
  printf ("\n");
  for (Index = 0; Index < 6; Index++) {
    printf (" %d\n",  num1[Index]);
  }
  printf ("\n");

}

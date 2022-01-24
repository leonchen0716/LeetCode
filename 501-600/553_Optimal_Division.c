#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// You are given an integer array nums. The adjacent integers in nums will perform the float division.
//
// For example, for nums = [2,3,4], we will evaluate the expression "2/3/4".
// However, you can add any number of parenthesis at any position to change the priority of operations.
// You want to add these parentheses such the value of the expression after the evaluation is maximum.
//
// Return the corresponding expression that has the maximum value in string format.
//
// Note: your expression should not contain redundant parenthesis.
//
char * optimalDivision(int* nums, int numsSize){
  //
  //  X1/X2/X3/../Xn will always be equal to (X1/X2) * Y, no matter how you place
  //  parentheses. i.e no matter how you place parentheses, X1 always goes to the
  //  numerator and X2 always goes to the denominator. Hence you just need to maximize
  //  Y. And Y is maximized when it is equal to X3 *..*Xn. So the answer is always
  //  X1/(X2/X3/../Xn) = (X1 *X3 *..*Xn)/X2
  //
  char *Ret;
  int  Index;
  int  Offset;
  int  Size;

  Ret = malloc (60);
  Offset = 0;
  Size = sprintf (&Ret[Offset], "%d", nums[0]);
  Offset += Size;
  if (numsSize == 1) {
    Ret[Offset] = 0;
    return Ret;
  }
  if (numsSize == 2) {
    Size = sprintf (&Ret[Offset], "/%d", nums[1]);
    Offset += Size;
    Ret[Offset] = 0;
    return Ret;
  }
  Size = sprintf (&Ret[Offset], "/(%d", nums[1]);
  Offset += Size;
  for (Index = 2; Index < numsSize; Index++) {
    Size = sprintf (&Ret[Offset], "/%d", nums[Index]);
    Offset += Size;
  }
  Size = sprintf (&Ret[Offset], ")");
  Offset += Size;
  Ret[Offset] = 0;

  return Ret;
}
//
// Example 1:
//
// Input: nums = [1000,100,10,2]
// Output: "1000/(100/10/2)"
// Explanation:
// 1000/(100/10/2) = 1000/((100/10)/2) = 200
// However, the bold parenthesis in "1000/((100/10)/2)" are redundant, since they don't influence the operation priority. So you should return "1000/(100/10/2)".
// Other cases:
// 1000/(100/10)/2 = 50
// 1000/(100/(10/2)) = 50
// 1000/100/10/2 = 0.5
// 1000/100/(10/2) = 2
// Example 2:
//
// Input: nums = [2,3,4]
// Output: "2/(3/4)"
// Example 3:
//
// Input: nums = [2]
// Output: "2"
//
void
main (
  void
  )
{
  int Nums1[4] = {1000,100,10,2};
  int Nums2[3] = {2,3,4};
  int Nums3[1] = {2};
  int Nums4[2] = {2,3};

  printf ("optimalDivision is %s\n", optimalDivision (Nums1, 4));
  printf ("optimalDivision is %s\n", optimalDivision (Nums2, 3));
  printf ("optimalDivision is %s\n", optimalDivision (Nums3, 1));
  printf ("optimalDivision is %s\n", optimalDivision (Nums4, 2));

}

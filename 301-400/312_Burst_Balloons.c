#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


//int maxCoins(int* nums, int size)
//{
//    int *nums1 = (int*)malloc(sizeof(int)*(size+2));
//    nums1[0] = nums1[size+1] = 1;
//    for(int i = 0; i < size; i++)
//        nums1[i+1] = nums[i];
//    size += 2;
//    int** maxs = (int**)malloc(sizeof(int*)*size); //maxs store the max result between index i and j exclusively;
//    for(int i = 0; i < size; i++)
//    {
//        maxs[i] = (int*)malloc(sizeof(int)*size);
//        memset(maxs[i], 0, sizeof(int)*size);
//    }
//    for(int i = 2; i < size; i++) {//start from length - 2 till length - size-1;
//        for(int left = 0; left+i < size; left++)
//        {
//            int right = left+i;
//            for(int j = left+1; j < right; j++)
//            {
//                int t = maxs[left][j]+maxs[j][right]+nums1[left]*nums1[right]*nums1[j];
//                printf ("The left is %d and right is %d and j is %d\n", left, right, j);
//                printf (" maxs[%d][%d]+maxs[%d][%d]+nums1[%d]*nums1[%d]*nums1[%d]=%d\n", left, j, j, right, left, right, j, t);
//                if(t > maxs[left][right])
//                    maxs[left][right] = t;
//            }
//        }
//    }
//    PrintTwoDimensionalArray (maxs, size, size);
//    return maxs[0][size-1]; //the max between the first and last - extra 1;
//}
//
// You are given n balloons, indexed from 0 to n - 1. Each balloon is painted with a
// number on it represented by an array nums. You are asked to burst all the balloons.
//
// If you burst the ith balloon, you will get nums[i - 1] * nums[i] * nums[i + 1] coins. If
//   i - 1 or i + 1 goes out of bounds of the array, then treat it as if there is a balloon
//     with a 1 painted on it.
//
// Return the maximum coins you can collect by bursting the balloons wisely.
//
// Input: nums = [3,1,5,8]
// Output: 167
// Explanation:
// nums = [3,1,5,8] --> [3,5,8] --> [3,8] --> [8] --> []
// coins =  3*1*5    +   3*5*8   +  1*3*8  + 1*8*1 = 167
//
// Input: nums = [1,5]
// Output: 10
//
// Runtime: 331 ms
// Memory Usage: 8.1 MB
//
int maxCoins(int* nums, int numsSize){
  //
  // Refer to the great explanation from https://www.youtube.com/watch?v=z3hu2Be92UA
  // The idea is using dynamic programing method to resolve this issue.
  // Right is larager than Left and B is last Ballon to burst. Therefore, the max value of
  // this case should be B * Left * Right + (Left + 1 to B -1) + (B + 1 to Right - 1)
  // Dp [Left][Right] = Dp[Left][B - 1] + Dp[B + 1][Right] + (n[Left - 1] * n[B] * n[Right + 1]
  // Left - 1 Left ...... B............Right Right + 1
  //
  int   *Num1;
  int   Index;
  int   **Dp;
  int   Left;
  int   Right;
  int   Select;
  int   Result;


  Num1 = (int *)malloc ((numsSize + 2) * sizeof (int));
  Num1[0] = 1;
  Num1[numsSize + 1] = 1;

  for (Index = 0; Index < numsSize; Index++) {
    Num1[Index + 1] = nums[Index];
  }
  Dp = (int **)malloc ((numsSize + 2) * sizeof (int *));
  for (Index = 0; Index < numsSize + 2; Index++) {
    Dp[Index] = (int *)calloc ((numsSize + 2), sizeof (int) );
  }

  for (Index = 1; Index <= numsSize; Index++) {
    for (Left = 1; Left <= numsSize - Index + 1; Left++) {
      Right = Left + Index - 1;
      for (Select = Left; Select <= Right; Select++) {
        if (Dp[Left][Right] < Num1[Left - 1] * Num1[Select] * Num1[Right + 1] + Dp[Left][Select - 1] + Dp[Select + 1][Right]) {
          Dp[Left][Right] = Num1[Left - 1] * Num1[Select] * Num1[Right + 1] + Dp[Left][Select - 1] + Dp[Select + 1][Right];
        }
      }
    }
  }
//  PrintTwoDimensionalArray (Dp, numsSize + 2, numsSize + 2);
//
//  Result = Dp[1][numsSize];
//  free (Num1);
//  for (Index = 0; Index < numsSize + 2; Index++) {
//    free (Dp[Index]);
//  }
//  free (Dp);
//  return Result;
  return Dp[1][numsSize];
}

void
main (
  void
  )
{
  int nums[4] = {3,1,5,8};
  int nums2[2] = {1, 5};

  printf ("The result is %d\n", maxCoins (nums, 4));
  printf ("The result is %d\n", maxCoins (nums2, 2));
}





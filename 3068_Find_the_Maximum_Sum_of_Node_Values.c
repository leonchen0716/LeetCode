#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
// There exists an undirected tree with n nodes numbered 0 to n - 1. You are given a 0-indexed 2D
// integer array edges of length n - 1, where edges[i] = [ui, vi] indicates that there is an edge
// between nodes ui and vi in the tree. You are also given a positive integer k, and a 0-indexed
// array of non-negative integers nums of length n, where nums[i] represents the value of the node
// numbered i.
//
// Alice wants the sum of values of tree nodes to be maximum, for which Alice can perform the
// following operation any number of times (including zero) on the tree:
//
// Choose any edge [u, v] connecting the nodes u and v, and update their values as follows:
// nums[u] = nums[u] XOR k
// nums[v] = nums[v] XOR k
// Return the maximum possible sum of the values Alice can achieve by performing the operation any number of times.
//
// Constraints:
//
// 2 <= n == nums.length <= 2 * 10^4
// 1 <= k <= 10^9
// 0 <= nums[i] <= 10^9
// edges.length == n - 1
// edges[i].length == 2
// 0 <= edges[i][0], edges[i][1] <= n - 1
// The input is generated such that edges represent a valid tree.
//
// Runtime   0      ms   Beats  100.00%
// Memory    25.09  MB   Beats  100.00%
//
long long maximumValueSum(int* nums, int numsSize, int k, int** edges, int edgesSize, int* edgesColSize) {
  long long   Res;
  long long   MinDiff;
  long long   Diff;
  long long   Total;
  long long   TotalDiff;
  int         Index;
  int         Cnt;

  Total     = 0;
  TotalDiff = 0;
  Cnt       = 0;
  MinDiff   = INT_MAX;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    Diff = (nums[Index] ^ k) - nums[Index];
    if (Diff > 0) {
      TotalDiff += Diff;
      Cnt++;
    }
    MinDiff = MIN (MinDiff, abs (Diff));
  }
  if ((Cnt & 1) == 1) {
    TotalDiff -= MinDiff;
  }

  return Total + TotalDiff;
}


void
main (
  void
  )
{
  int nums1[] = {1,2,1};
  int edges1[2][2] = {{0,1},{0,2}};
  int nums2[] = {2,3};
  int edges2[1][2] = {{0,1}};
  int nums3[] = {7,7,7,7,7,7};
  int edges3[5][2] =  {{0,1},{0,2},{0,3},{0,4},{0,5}};
  int nums4[] = {0,92,56,3,34,23,56};
  int edges4[6][2] =  {{2,6},{4,1},{5,0},{1,0},{3,1},{6,3}};
  int Res;
  int Row;
  int Cols;
  int **edges;


  //
  // Example 1:
  //
  //
  // Input: nums = [1,2,1], k = 3, edges = [[0,1],[0,2]]
  // Output: 6
  // Explanation: Alice can achieve the maximum sum of 6 using a single operation:
  // - Choose the edge [0,2]. nums[0] and nums[2] become: 1 XOR 3 = 2, and the array nums becomes: [1,2,1] -> [2,2,2].
  // The total sum of values is 2 + 2 + 2 = 6.
  // It can be shown that 6 is the maximum achievable sum of values.
  // Example 2:
  //
  //
  // Input: nums = [2,3], k = 7, edges = [[0,1]]
  // Output: 9
  // Explanation: Alice can achieve the maximum sum of 9 using a single operation:
  // - Choose the edge [0,1]. nums[0] becomes: 2 XOR 7 = 5 and nums[1] become: 3 XOR 7 = 4, and the array nums becomes: [2,3] -> [5,4].
  // The total sum of values is 5 + 4 = 9.
  // It can be shown that 9 is the maximum achievable sum of values.
  // Example 3:
  //
  //
  // Input: nums = [7,7,7,7,7,7], k = 3, edges = [[0,1],[0,2],[0,3],[0,4],[0,5]]
  // Output: 42
  // Explanation: The maximum achievable sum is 42 which can be achieved by Alice performing no operations.
  //

//  edges = malloc (2 * sizeof(int *));
//  for (Row = 0; Row < 2; Row++) {
//    edges[Row] = malloc (2 * sizeof(int));
//    memcpy (edges[Row], edges1[Row], sizeof(int) * 2);
//  }
//  Cols = 2;
//  Res = maximumValueSum (nums1, sizeof(nums1) / sizeof(int), 3, edges, 2, &Cols);
//  if (Res == 6) {
//    printf ("The value of maximumValueSum is %d. Test result is passed\n", Res);
//  } else {
//    printf ("The expected value of maximumValueSum is %d, but the value is %d. Test result is failed\n", 6, Res);
//  }
//
//  edges = malloc (1 * sizeof(int *));
//  for (Row = 0; Row < 1; Row++) {
//    edges[Row] = malloc (2 * sizeof(int));
//    memcpy (edges[Row], edges2[Row], sizeof(int) * 2);
//  }
//  Cols = 2;
//  Res = maximumValueSum (nums2, sizeof(nums2) / sizeof(int), 7, edges, 1, &Cols);
//  if (Res == 9) {
//    printf ("The value of maximumValueSum is %d. Test result is passed\n", Res);
//  } else {
//    printf ("The expected value of maximumValueSum is %d, but the value is %d. Test result is failed\n", 9, Res);
//  }
//
//  edges = malloc (5 * sizeof(int *));
//  for (Row = 0; Row < 5; Row++) {
//    edges[Row] = malloc (2 * sizeof(int));
//    memcpy (edges[Row], edges3[Row], sizeof(int) * 2);
//  }
//  Cols = 2;
//  Res = maximumValueSum (nums3, sizeof(nums3) / sizeof(int), 3, edges, 5, &Cols);
//  if (Res == 42) {
//    printf ("The value of maximumValueSum is %d. Test result is passed\n", Res);
//  } else {
//    printf ("The expected value of maximumValueSum is %d, but the value is %d. Test result is failed\n", 42, Res);
//  }

  edges = malloc (6 * sizeof(int *));
  for (Row = 0; Row < 6; Row++) {
    edges[Row] = malloc (2 * sizeof(int));
    memcpy (edges[Row], edges4[Row], sizeof(int) * 2);
  }
  Cols = 2;
  Res = maximumValueSum (nums4, sizeof(nums4) / sizeof(int), 7, edges, 6, &Cols);
  if (Res == 288) {
    printf ("The value of maximumValueSum is %d. Test result is passed\n", Res);
  } else {
    printf ("The expected value of maximumValueSum is %d, but the value is %d. Test result is failed\n", 288, Res);
  }

}
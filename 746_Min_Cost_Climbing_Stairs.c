#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

#if 0
int MinCost (int *cost, int costSize) {
  if  (costSize <= 0) {
    return 0;
  }
  if (costSize == 1 || costSize == 2) {
    return cost[costSize - 1];
  }
  return cost[costSize - 1] + MIN (MinCost (cost, costSize - 1), MinCost (cost, costSize - 2));
}
//
// You are given an integer array cost where cost[i] is the cost of ith step on a staircase.
// Once you pay the cost, you can either climb one or two steps.
//
// You can either start from the step with index 0, or the step with index 1.
//
// Return the minimum cost to reach the top of the floor.
//
int minCostClimbingStairs(int* cost, int costSize){

  return MIN (MinCost (cost, costSize), MinCost (cost, costSize - 1));
}
#endif
#if 1
//
// You are given an integer array cost where cost[i] is the cost of ith step on a staircase.
// Once you pay the cost, you can either climb one or two steps.
//
// You can either start from the step with index 0, or the step with index 1.
//
// Return the minimum cost to reach the top of the floor.
//
// Runtime: 6 ms
// Memory Usage: 5.8 MB
//
int minCostClimbingStairs(int* cost, int costSize){
  int  Index;

  for (Index = 2; Index < costSize; Index++) {
    if (cost[Index - 1] < cost[Index - 2]) {
      cost[Index] += cost[Index - 1];
    } else {
      cost[Index] += cost[Index - 2];
    }
//    cost[Index] += MIN (cost[Index - 1], cost[Index - 2]);
  }
  if (cost[costSize - 1] < cost[costSize - 2]) {
    return cost[costSize - 1];
  }
  return cost[costSize - 2];
//  return MIN (cost[costSize - 1], cost[costSize - 2]);
}
#endif
//
// Example 1:
//
// Input: cost = [10,15,20]
// Output: 15
// Explanation: You will start at index 1.
// - Pay 15 and climb two steps to reach the top.
// The total cost is 15.
// Example 2:
//
// Input: cost = [1,100,1,1,1,100,1,1,100,1]
// Output: 6
// Explanation: You will start at index 0.
// - Pay 1 and climb two steps to reach index 2.
// - Pay 1 and climb two steps to reach index 4.
// - Pay 1 and climb two steps to reach index 6.
// - Pay 1 and climb one step to reach index 7.
// - Pay 1 and climb two steps to reach index 9.
// - Pay 1 and climb one step to reach the top.
// The total cost is 6.
//
void
main (
  void
  )
{
  int Nums1[] = {10,15,20};
  int Nums2[] = {1,100,1,1,1,100,1,1,100,1};


  printf ("minCostClimbingStairs is %d\n", minCostClimbingStairs (Nums1, 3));   //15
  printf ("smallestDistancePair is %d\n", minCostClimbingStairs (Nums2, 10));    //6


}



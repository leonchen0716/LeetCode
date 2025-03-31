#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


int Cmp(const void *a, const void *b)
{
 return (int)(*(long long*)a - *(long long*)b);
}
// 
// You have k bags. You are given a 0-indexed integer array weights where weights[i] is the weight of the ith marble. 
// You are also given the integer k.
// 
// Divide the marbles into the k bags according to the following rules:
// 
// No bag is empty.
// If the ith marble and jth marble are in a bag, then all marbles with an index between the ith and jth indices should 
//   also be in that same bag.
// If a bag consists of all the marbles with an index from i to j inclusively, then the cost of the bag is weights[i] + weights[j].
// The score after distributing the marbles is the sum of the costs of all the k bags.
// 
// Return the difference between the maximum and minimum scores among marble distributions.
// 
// <= k <= weights.length <= 10^5
// <= weights[i] <= 10^9
//
// 
// Runtime  56    ms     Beats  100.00%
// Memory   24.58 MB     Beats  100.00%
// 
//
long long putMarbles(int* weights, int weightsSize, int k) {
  long long   *Result;       
  long long   *PairWeight;
  long long   Max;
  long long   Min;
  int         Index;
  
  if (k == 1 || weightsSize == k) {
    return 0;
  }
  //
  // Calculate all of possible weight pair and sort them from low to high.
  //
  PairWeight = calloc ((weightsSize - 1), sizeof (long long));
  for (Index = 0; Index < weightsSize - 1; Index++) {
     PairWeight[Index] =  weights[Index] + weights[Index + 1];
  }
  qsort (PairWeight, weightsSize - 1, sizeof (long long)  , Cmp);
  
  //
  // The Min value will be weights[0] + k -1 smallest items + weights[weightsSize - 1]
  // The Max value will be weights[0] + k -1 largest  items + weights[weightsSize - 1]
  //
  Min = weights[0] + weights[weightsSize - 1];
  Max = weights[0] + weights[weightsSize - 1];
  for (Index = 0; Index < k - 1; Index++) {
    Min += PairWeight[Index];
    Max += PairWeight[weightsSize - Index - 2];
  }
  
  return Max - Min; 
}


int
main (
  void
  )
{
  int  Result;
  int  Logs1[4] = {1,3,5,1};
  int  Logs2[2] = {1,3};
  //
  //Example 1:
  //
  //Input: weights = [1,3,5,1], k = 2
  //Output: 4
  //Explanation: 
  //The distribution [1],[3,5,1] results in the minimal score of (1+1) + (3+1) = 6. 
  //The distribution [1,3],[5,1], results in the maximal score of (1+3) + (5+1) = 10. 
  //Thus, we return their difference 10 - 6 = 4.
  //Example 2:
  //
  //Input: weights = [1, 3], k = 2
  //Output: 0
  //Explanation: The only distribution possible is [1],[3]. 
  //Since both the maximal and minimal score are the same, we return 0.
  //

  printf ("\n\n");

  Result = putMarbles (Logs1, sizeof (Logs1) / sizeof (int), 2);
  if (Result == 4) {
    printf ("The different value is 4 and result is passed.\n");
  } else {
    printf ("The different value is 4 but the result is %d so it is failed.\n", Result);
  }
   Result = putMarbles (Logs2, sizeof (Logs2) / sizeof (int), 2);
  if (Result == 0) {
    printf ("The different value is 0 and result is passed.\n");
  } else {
    printf ("The different value is 0 but the result is %d so it is failed.\n", Result);
  }
}
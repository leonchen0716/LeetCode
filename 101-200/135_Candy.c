#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#if 0
//
//There are n children standing in a line. Each child is assigned a rating value given in
//the integer array ratings.
//
//You are giving candies to these children subjected to the following requirements:
//
//Each child must have at least one candy.
//Children with a higher rating get more candies than their neighbors.
//Return the minimum number of candies you need to have to distribute the candies to the
//children.
//
//Input: ratings = [1,0,2]  -> [2,1,2]
//Output: 5
//Explanation: You can allocate to the first, second and third child with 2, 1, 2 candies respectively.
//
//Input: ratings = [1,2,2]  -> [1,2,1]
//Output: 4
//Explanation: You can allocate to the first, second and third child with 1, 2, 1 candies respectively.
//The third child gets 1 candy because it satisfies the above two conditions.
//
//Input: ratings = [1,1,1]
//Output: 3
//
//Input: ratings = [5,4,3,3,2,1,1,7,6] -> [ 3,2,1,3,2,1,1,2,1]
//Output: 16
//
//Runtime 13 ms
//Beats 76.34% of users with C
//Memory 7.33 MB
//Beats 21.24% of users with C
//
int candy(int* ratings, int ratingsSize){
  int   Index;
  int   *Result;
  int   Count;
  int   Start;
  int   End;
  int   Sum;

  //
  // Enhance solution to needn't calculate sum in another loop.
  // Instead, calculate the sum in the first loop to improve performance.
  //
  Result = (int *) malloc (ratingsSize * sizeof (int));
  Index = 0;
  Sum = 0;
  while (Index < ratingsSize) {
    Count = Index;
    while (Count < ratingsSize - 1 && ratings[Count + 1] <= ratings[Count]) {
      Count++;
    }
    //
    // Now, from Start to End is a descending or equal list.
    // we can calculate the suitable minimum candies to Result.
    //
    Result[Count] = 1;
    Sum++;
    for (End = Count - 1; End >= Index; End--) {
       if (ratings[End] > ratings[End + 1]) {
        Result[End] = Result[End + 1] + 1;
      } else {
        Result[End] = 1;
      }
      Sum += Result[End];
    }
    //
    // After parsing the descending list, need make sure the relationship between
    // last item and previous result...
    //
    if (Index != 0 && Result[Index] <= Result[Index - 1]) {
      Sum += (Result[Index - 1] - Result[Index] + 1);
      Result[Index] = Result[Index - 1] + 1;
    }
    Index = Count + 1;
  }
//  Sum = 0;
//  for (Index = 0; Index < ratingsSize; Index++) {
//    Sum += Result[Index];
//  }
  return Sum;
}
#endif

//
//There are n children standing in a line. Each child is assigned a rating value given in
//the integer array ratings.
//
//You are giving candies to these children subjected to the following requirements:
//
//Each child must have at least one candy.
//Children with a higher rating get more candies than their neighbors.
//Return the minimum number of candies you need to have to distribute the candies to the
//children.
//
//Input: ratings = [1,0,2]  -> [2,1,2]
//Output: 5
//Explanation: You can allocate to the first, second and third child with 2, 1, 2 candies respectively.
//
//Input: ratings = [1,2,2]  -> [1,2,1]
//Output: 4
//Explanation: You can allocate to the first, second and third child with 1, 2, 1 candies respectively.
//The third child gets 1 candy because it satisfies the above two conditions.
//
//Input: ratings = [1,1,1]
//Output: 3
//
//Input: ratings = [5,4,3,3,2,1,1,7,6] -> [ 3,2,1,3,2,1,1,2,1]
//Output: 16
//
//Runtime     1 ms  Beats  40.98%
//Memory   9.70 MB  Beats  43.93%
//
int candy(int* ratings, int ratingsSize){
  int   Index;
  int   *Result;
  int   Sum;

  //
  // Refer to https://leetcode.com/problems/candy/solutions/4037646/99-20-greedy-two-one-pass/?envType=daily-question&envId=2025-06-02
  // 1. initializ all of the member to 1 in the result buffer first.
  // 2. Check from index 1 to index ratingsSize - 1. if ratings[i - 1] < ratings[i], Result[i] = Result[i - 1] + 1
  // 3. Check from index ratingsSize - 1 to  index 0. if ratings[i + 1] < ratings[i] and Resut[i] < Resut[i + 1] + 1, Result[i] = Result[i + 1] + 1
  //
  Result = (int *) malloc (ratingsSize * sizeof (int));
  for (Index = 0; Index < ratingsSize; Index++) {
    Result[Index] = 1;
  }
  for (Index = 1; Index < ratingsSize; Index++) {
    if (ratings[Index] > ratings[Index - 1]) {
      Result[Index] = Result[Index - 1] + 1;
    }
  }

  for (Index = ratingsSize - 2; Index >= 0; Index--) {
    //
    // Only need update data if ratings[Index] > ratings[Index + 1] and
    // Result[Index] < Result[Index + 1] + 1.
    //
    if (ratings[Index] <= ratings[Index + 1] ||
        Result[Index] >= Result[Index + 1] + 1) {
      continue;
    }
    Result[Index] = Result[Index + 1] + 1;
  }
  Sum = 0;
  for (Index = 0; Index < ratingsSize; Index++) {
    Sum += Result[Index];
  }
  free (Result);
  return Sum;
}

int
main (
  void
  )
{
  int  Rate1[3] = {1,0,2};
  int  Rate2[3] = {1,2,2};
  int  Rate3[3] = {1,1,1};
  int  Rate4[9] = {5,4,3,3,2,1,1,7,6};
  int  Rate5[6] = {1,3,3,3,2,1};
  int  Result;

  Result = candy (Rate1, sizeof(Rate1) /sizeof(int));
  if (Result == 5) {
    printf ("The candy sum is %d and test result is passed\n", Result);
  } else {
    printf ("The expected result of candy sum is %d but it is %d. The test result is failed\n", 5, Result);
  }

  Result = candy (Rate2, sizeof(Rate2) / sizeof(int));
  if (Result == 4) {
    printf ("The candy sum is %d and test result is passed\n", Result);
  } else {
    printf ("The expected result of candy sum is %d but it is %d. The test result is failed\n", 4, Result);
  }

  Result = candy (Rate3, sizeof(Rate3) / sizeof(int));
  if (Result == 3) {
    printf ("The candy sum is %d and test result is passed\n", Result);
  } else {
    printf ("The expected result of candy sum is %d but it is %d. The test result is failed\n", 3, Result);
  }

  Result = candy (Rate4, sizeof(Rate4) / sizeof(int));
  if (Result == 16) {
    printf ("The candy sum is %d and test result is passed\n", Result);
  } else {
    printf ("The expected result of candy sum is %d but it is %d. The test result is failed\n", 16, Result);
  }

  Result = candy (Rate5, sizeof(Rate5) / sizeof(int));
  if (Result == 10) {
    printf ("The candy sum is %d and test result is passed\n", Result);
  } else {
    printf ("The expected result of candy sum is %d but it is %d. The test result is failed\n", 10, Result);
  }

}
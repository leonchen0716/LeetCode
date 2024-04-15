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

int
main (
  void
  )
{
  int  Rate1[3] = {1,0,2};
  int  Rate2[3] = {1,2,2};
  int  Rate3[3] = {1,1,1};
  int  Rate4[9] = {5,4,3,3,2,1,1,7,6};


  printf ("The candy sum is %d\n", candy (Rate1, sizeof(Rate1) /sizeof(int)));
  printf ("The candy sum is %d\n", candy (Rate2, sizeof(Rate2) / sizeof(int)));
  printf ("The candy sum is %d\n", candy (Rate3, sizeof(Rate3) / sizeof(int)));
  printf ("The candy sum is %d\n", candy (Rate4, sizeof(Rate4) / sizeof(int)));
}
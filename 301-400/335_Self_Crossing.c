#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
//
// You are given an array of integers distance.
//
// You start at point (0,0) on an X-Y plane and you move distance[0] meters to
// the north, then distance[1] meters to the west, distance[2] meters to the south,
// distance[3] meters to the east, and so on. In other words, after each move, your
// direction changes counter-clockwise.
//
// Return true if your path crosses itself, and false if it does not.
//
// Input: distance = [2,1,1,2]
// Output: true
//
// Input: distance = [1,2,3,4]
// Output: false
//
// Input: distance = [1,1,1,1]
// Output: true
//
// Runtime: 20 ms
// Memory Usage: 10.2 MB
//
bool isSelfCrossing(int* distance, int distanceSize){

/*               i-2
    case 1 : i-1¢z¢w¢{
                ¢|¢w¢q¢w>i
                 i-3

                    i-2
    case 2 : i-1 ¢z¢w¢w¢w¢w¢{
                 ¢|¢wùùùù>¢}i-3
                 i  i-4      (i overlapped i-4)

    case 3 :    i-4
               ¢z¢w¢w¢{
               ¢xi<¢q¢w¢{
            i-3¢x i-5¢xi-1
               ¢|¢w¢w¢w¢w¢}
                i-2

*/
  int  Index;
  for(int Index = 3; Index < distanceSize; Index++)
  {
      if(distance[Index] >= distance[Index - 2] && distance[Index - 1] <= distance[Index - 3]) {
        return true;
      }
      if(Index >= 4 && distance[Index - 1] == distance[Index - 3] && distance[Index] + distance[Index - 4] >= distance[Index - 2]) {
        return true;
      }
      if(Index >= 5 && distance[Index - 2] >= distance[Index - 4] && distance[Index] + distance[Index - 4] >= distance[Index - 2] &&
         distance[Index - 1] + distance[Index - 5] >= distance[Index - 3] && distance[Index - 1] <= distance[Index - 3]) {
        return true;
      }
  }
  return false;

}

int
main (
  void
  )
{

// Input: distance = [2,1,1,2]
// Output: true
//
// Input: distance = [1,2,3,4]
// Output: false
//
// Input: distance = [1,1,1,1]
// Output: true
//

  int Nums1[4] = {2,1,1,2};
  int Nums2[4] = {1,2,3,4};
  int Nums3[4] = {1,1,1,1};

  printf ("Is self crossing? %s\n", isSelfCrossing (Nums1, 4) ? "True" : "False");
  printf ("Is self crossing? %s\n", isSelfCrossing (Nums2, 4) ? "True" : "False");
  printf ("Is self crossing? %s\n", isSelfCrossing (Nums3, 4) ? "True" : "False");

}









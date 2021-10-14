#include <stdio.h>
#include <stdbool.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
int maxArea2(int* height, int heightSize){

  int    IndexStart;
  int    IndexEnd;
  int    Max;

  Max = 0;
  for (IndexStart = 0; IndexStart < heightSize; IndexStart++) {
    if (Max > (heightSize - IndexStart - 1) * height[IndexStart]) {
      continue;
    }
    for (IndexEnd = heightSize - 1; IndexEnd > IndexStart; IndexEnd--) {
      Max = MAX (Max, (IndexEnd - IndexStart) * MIN (height[IndexStart], height[IndexEnd]));
    }
  }
  return Max;

}

//
// Use Two pointer Approach to rewrite again.
//
int maxArea(int* height, int heightSize){

  int    IndexStart;
  int    IndexEnd;
  int    ValStart;
  int    ValEnd;
  int    Max;

  Max = 0;
  IndexStart = 0;
  IndexEnd = heightSize - 1;
  while (IndexEnd > IndexStart)  {
    ValStart = height[IndexStart];
    ValEnd   = height[IndexEnd];
    Max = MAX (Max, (IndexEnd - IndexStart) * MIN (height[IndexStart], height[IndexEnd]));
    if (ValEnd > ValStart) {
      IndexStart++;
      while (IndexEnd > IndexStart && height[IndexStart] <= ValStart) {
        IndexStart++;
      }
    } else {
      IndexEnd--;
      while (IndexEnd > IndexStart && height[IndexEnd] <= ValEnd)  {
        IndexEnd--;
      }
    }
  }
  return Max;

}

//
// need study this solution.
//
//int maxArea3(int* height, int heightSize){
//
//       int max_area=INT_MIN; // will store the value of maximum possible area
//       int n=height.size(); //size of the conatiner
//       //using two pointer approach we can initialize i to 0th index and j to
//       //n-1 th index
//       int i=0, j=n-1, area=0;
//       while(i<j)
//       {
//           int val1=height[i]; // val at index i
//           int val2=height[j]; // val at index j
//           //find the minimum of both val1 and val2 and store in val
//           int val = min(val1,val2);
//           //abs(j-1) stores the breadth of the rectangle
//           area= abs(j-i)*val;
//           // if max_area is smaller than area
//           if(max_area < area)
//           {
//              max_area = area;
//           }
//           //if val1 is less than val2
//           if (val1 < val2)
//           {
//               //increment i till its previous height is more than current height
//                do
//                {
//                    i++;
//                }while(i<j && height[i-1]>=height[i]);
//           }
//           //if val2 is less than val1
//           else
//           {
//               //decrement j till its following height is more tha the current
//               //height
//                do
//                {
//                    j--;
//                } while (j>i && height[j+1]>=height[j]);
//            }
//       }
//       return max_area;
//       //Time Complexity O(n)
//}

main (
  void
  )
{
  int height1[] = {1,8,6,2,5,4,8,3,7};
  int height2[] = {1,1};
  int height3[] = {4,3,2,1,4};
  int height4[] = {1,2,1};

  printf ("The value is %d\n", maxArea (height1, sizeof (height1) / sizeof (int)));
  printf ("The value is %d\n", maxArea (height2, sizeof (height2) / sizeof (int)));
  printf ("The value is %d\n", maxArea (height3, sizeof (height3) / sizeof (int)));
  printf ("The value is %d\n", maxArea (height4, sizeof (height4) / sizeof (int)));
}
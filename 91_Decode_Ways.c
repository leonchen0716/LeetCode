#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

//
// Given an array nums with n objects colored red, white, or blue, sort them in-place so that objects of the same color are adjacent, with the colors in the order red, white, and blue.
//
// We will use the integers 0, 1, and 2 to represent the color red, white, and blue, respectively.
//
// You must solve this problem without using the library's sort function.
//  Ex:
// Input: nums = [2,0,2,1,1,0]
// Output: [0,0,1,1,2,2]
//
// For the first skim, I think use quick sort is suitable and it is O(n logn)
// However, the value in the array only can be 0, 1 or 2. Maybe we can use
// O (3n) or O(2n) even O (n) to implement this function.
//
void sortColors(int* nums, int numsSize){
  int  Low;
  int  Mid;
  int  High;

  Low  = 0;
  Mid  = 0;
  High = numsSize - 1;

  while (Mid <= High) {
    if (nums[Mid] == 0) {
      SWAP (nums[Low], nums[Mid]);
      Low++;
      Mid++;
    } else if (nums[Mid] == 1) {
      Mid++;
    } else {
     SWAP (nums[High], nums[Mid]);
     High--;
    }
  }
}
//
//A message containing letters from A-Z can be encoded into numbers using the following mapping:
//
//'A' -> "1"
//'B' -> "2"
//...
//'Z' -> "26"
//To decode an encoded message, all the digits must be grouped then mapped back into letters using the reverse of the mapping above (there may be multiple ways). For example, "11106" can be mapped into:
//
//"AAJF" with the grouping (1 1 10 6)
//"KJF" with the grouping (11 10 6)
//Note that the grouping (1 11 06) is invalid because "06" cannot be mapped into 'F' since "6" is different from "06".
//
//Given a string s containing only digits, return the number of ways to decode it.
//
//The answer is guaranteed to fit in a 32-bit integer.
//
//Input: s = "226"
//Output: 3
//Explanation: "226" could be decoded as "BZ" (2 26), "VF" (22 6), or "BBF" (2 2 6).
//
//Input: s = "06"
//Output: 0
//Explanation: "06" cannot be mapped to "F" because of the leading zero ("6" is different from "06").
//
int numDecodings(char * s){
  int Len;
  int *Dp;
  int Index;
  int Result;

  if (s[0] == '0') {
    return 0;
  }
  Len = strlen (s);
  Dp = calloc (Len, sizeof (int));
  Dp[0] = 1;
  for (Index = 1; Index < Len; Index++) {
    //
    // Same with previous ways if using want character and the character is >= 1 and <= 9.
    //
    if (s[Index] >= '1' && s[Index] <= '9') {
      Dp[Index] = Dp[Index -1];
    }
    //
    // Need add the ways if it can be decoding with two characters.
    //
    if (s[Index - 1] == '1' || (s[Index - 1] == '2' && s[Index] <= '6')) {
      Dp[Index] += Index >=2 ? Dp[Index -2] : 1;
    }
  }
  Result = Dp[Len - 1];
  free(Dp);
  return Result;
}

void
main (
  void
  )
{
  printf ("numDecodings is %d\n", numDecodings("27"));
}
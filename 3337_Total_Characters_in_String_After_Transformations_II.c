#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"



#define SWAP_PTR(a,b) {int *c; c = a; a = b; b = c;}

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
//
// You are given a string s consisting of lowercase English letters, an integer t representing the
// number of transformations to perform, and an array nums of size 26. In one transformation, every
// character in s is replaced according to the following rules:
//
// Replace s[i] with the next nums[s[i] - 'a'] consecutive characters in the alphabet. For example,
// if s[i] = 'a'  and nums[0] = 3, the character 'a' transforms into the next 3 consecutive characters
// ahead of it, which results in "bcd".
// The transformation wraps around the alphabet if it exceeds 'z'. For example, if s[i] = 'y' and
// nums[24] = 3, the character 'y' transforms into the next 3 consecutive characters ahead of it,
// which results in "zab".
// Return the length of the resulting string after exactly t transformations.
//
// Since the answer may be very large, return it modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters.
// 1 <= t <= 10^9
// nums.length == 26
// 1 <= nums[i] <= 25
//
int lengthAfterTransformations(char* s, int t, int* nums, int numsSize) {
  int  *Cnt;
  int  *Temp;
  int  Index;
  int  NIndex;
  int  Offset;
  int  Times;
  int  Mod = 1000000007;
  long long  Result;

  //
  // Using DP to resolve this problem.
  //
  Cnt  = calloc (26, sizeof(int));
  Temp = calloc (26,  sizeof(int));
  //
  // calculate the count of every character.
  //
  for (Index = 0; s[Index] != 0; Index++) {
    Cnt[s[Index] - 'a']++;
  }

  for (Times = 0; Times < t; Times++) {
    memset (Temp, 0, 26 * sizeof(int));
    //
    // a -> b, b -> c, ......., y -> z, z->y
    //
    for (Index = 0; Index < 26; Index++) {
      for (NIndex  = 0; NIndex < nums[Index]; NIndex++) {
        Offset = (Index + 1 + NIndex) % 26;
        Temp[Offset] = (Temp[Offset] + Cnt[Index]) % Mod;
      }
    }
    SWAP_PTR (Cnt, Temp);
  }
  Result = 0;

  for (Index = 0; Index < 26; Index++) {
    Result += Cnt[Index];
  }
  Result %= Mod;

  return Result;
}


int
main (
  void
  )
{

  int Result;
  int Num1[] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2};
  int Num2[] = {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};

  // Example 1:
  //
  // Input: s = "abcyy", t = 2, nums = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2]
  //
  // Output: 7
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  //
  // 'a' becomes 'b' as nums[0] == 1
  // 'b' becomes 'c' as nums[1] == 1
  // 'c' becomes 'd' as nums[2] == 1
  // 'y' becomes 'z' as nums[24] == 1
  // 'y' becomes 'z' as nums[24] == 1
  // String after the first transformation: "bcdzz"
  // Second Transformation (t = 2):
  //
  // 'b' becomes 'c' as nums[1] == 1
  // 'c' becomes 'd' as nums[2] == 1
  // 'd' becomes 'e' as nums[3] == 1
  // 'z' becomes 'ab' as nums[25] == 2
  // 'z' becomes 'ab' as nums[25] == 2
  // String after the second transformation: "cdeabab"
  // Final Length of the string: The string is "cdeabab", which has 7 characters.
  //
  // Example 2:
  //
  // Input: s = "azbk", t = 1, nums = [2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2]
  //
  // Output: 8
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  //
  // 'a' becomes 'bc' as nums[0] == 2
  // 'z' becomes 'ab' as nums[25] == 2
  // 'b' becomes 'cd' as nums[1] == 2
  // 'k' becomes 'lm' as nums[10] == 2
  // String after the first transformation: "bcabcdlm"
  // Final Length of the string: The string is "bcabcdlm", which has 8 characters.
  //
  printf ("\n\n");


  Result = lengthAfterTransformations ("abcyy", 2, Num1, sizeof(Num1) / sizeof(int));

  if (Result == 7) {
    printf ("The lengthAfterTransformations is 7 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 7 but the result is %d so it is failed.\n", Result);
  }

  Result = lengthAfterTransformations ("azbk", 1, Num2, sizeof(Num2) / sizeof(int));

  if (Result == 8) {
    printf ("The lengthAfterTransformations is 8 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 8 but the result is %d so it is failed.\n", Result);
  }


}
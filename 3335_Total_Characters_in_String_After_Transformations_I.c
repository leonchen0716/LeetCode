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
// You are given a string s and an integer t, representing the number of transformations to perform. In one transformation,
// every character in s is replaced according to the following rules:
//
// If the character is 'z', replace it with the string "ab".
// Otherwise, replace it with the next character in the alphabet. For example, 'a' is replaced with 'b', 'b' is replaced with 'c', and so on.
// Return the length of the resulting string after exactly t transformations.
//
// Since the answer may be very large, return it modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters.
// 1 <= t <= 10^5
//
// Runtime  130   ms  Beats  100.00%
// Memory   11.47 MB  Beats  100.00%
 //
int lengthAfterTransformations(char* s, int t) {
  int  *Cnt;
  int  *Temp;
  int  Index;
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
    Temp[0] = 0;
    //
    // a -> b, b -> c, ......., y -> z
    //
    for (Index = 0; Index < 25; Index++) {
      Temp[Index + 1] = Cnt[Index];
    }
    //
    // z -> a, b
    //
    Temp[0] = (Temp[0] + Cnt[25]) % Mod;
    Temp[1] = (Temp[1] + Cnt[25]) % Mod;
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

  //
  //
  // Example 1:
  //
  // Input: s = "abcyy", t = 2
  //
  // Output: 7
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  // 'a' becomes 'b'
  // 'b' becomes 'c'
  // 'c' becomes 'd'
  // 'y' becomes 'z'
  // 'y' becomes 'z'
  // String after the first transformation: "bcdzz"
  // Second Transformation (t = 2):
  // 'b' becomes 'c'
  // 'c' becomes 'd'
  // 'd' becomes 'e'
  // 'z' becomes "ab"
  // 'z' becomes "ab"
  // String after the second transformation: "cdeabab"
  // Final Length of the string: The string is "cdeabab", which has 7 characters.
  // Example 2:
  //
  // Input: s = "azbk", t = 1
  //
  // Output: 5
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  // 'a' becomes 'b'
  // 'z' becomes "ab"
  // 'b' becomes 'c'
  // 'k' becomes 'l'
  // String after the first transformation: "babcl"
  // Final Length of the string: The string is "babcl", which has 5 characters.
  //
  printf ("\n\n");


  Result = lengthAfterTransformations ("abcyy", 2);

  if (Result == 7) {
    printf ("The lengthAfterTransformations is 7 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 7 but the result is %d so it is failed.\n", Result);
  }

  Result = lengthAfterTransformations ("azbk", 1);

  if (Result == 5) {
    printf ("The lengthAfterTransformations is 5 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 5 but the result is %d so it is failed.\n", Result);
  }


}
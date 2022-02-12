#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//
// 91_Decode_Ways.c solution
//
////
////A message containing letters from A-Z can be encoded into numbers using the following mapping:
////
////'A' -> "1"
////'B' -> "2"
////...
////'Z' -> "26"
////To decode an encoded message, all the digits must be grouped then mapped back into letters using the reverse of the mapping above (there may be multiple ways). For example, "11106" can be mapped into:
////
////"AAJF" with the grouping (1 1 10 6)
////"KJF" with the grouping (11 10 6)
////Note that the grouping (1 11 06) is invalid because "06" cannot be mapped into 'F' since "6" is different from "06".
////
////Given a string s containing only digits, return the number of ways to decode it.
////
////The answer is guaranteed to fit in a 32-bit integer.
////
////Input: s = "226"
////Output: 3
////Explanation: "226" could be decoded as "BZ" (2 26), "VF" (22 6), or "BBF" (2 2 6).
////
////Input: s = "06"
////Output: 0
////Explanation: "06" cannot be mapped to "F" because of the leading zero ("6" is different from "06").
////
//int numDecodings(char * s){
//  int Len;
//  int *Dp;
//  int Index;
//  int Result;
//
//  if (s[0] == '0') {
//    return 0;
//  }
//  Len = strlen (s);
//  Dp = calloc (Len, sizeof (int));
//  Dp[0] = 1;
//  for (Index = 1; Index < Len; Index++) {
//    //
//    // Same with previous ways if using want character and the character is >= 1 and <= 9.
//    //
//    if (s[Index] >= '1' && s[Index] <= '9') {
//      Dp[Index] = Dp[Index -1];
//    }
//    //
//    // Need add the ways if it can be decoding with two characters.
//    //
//    if (s[Index - 1] == '1' || (s[Index - 1] == '2' && s[Index] <= '6')) {
//      Dp[Index] += Index >=2 ? Dp[Index -2] : 1;
//    }
//  }
//  Result = Dp[Len - 1];
//  free(Dp);
//  return Result;
//}


void
PrintArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

//
// A message containing letters from A-Z can be encoded into numbers using the following mapping:
//
// 'A' -> "1"
// 'B' -> "2"
// ...
// 'Z' -> "26"
// To decode an encoded message, all the digits must be grouped then mapped back into letters using
// the reverse of the mapping above (there may be multiple ways). For example, "11106" can be mapped into:
//
// "AAJF" with the grouping (1 1 10 6)
// "KJF" with the grouping (11 10 6)
// Note that the grouping (1 11 06) is invalid because "06" cannot be mapped into 'F' since "6" is different from "06".
//
// In addition to the mapping above, an encoded message may contain the '*' character, which can represent any digit from '1' to '9' ('0' is excluded). For example, the encoded message "1*" may represent any of the encoded messages "11", "12", "13", "14", "15", "16", "17", "18", or "19". Decoding "1*" is equivalent to decoding any of the encoded messages it can represent.
//
// Given a string s consisting of digits and '*' characters, return the number of ways to decode it.
//
// Since the answer may be very large, return it modulo 10^9 + 7.
//
// Runtime: 20 ms
// Memory Usage: 16.3 MB
//
int numDecodings(char * s){
  int       Len;
  long long *Dp;
  int       Index;
  int       Result;
  char      First;
  char      Second;

  //
  // Based on 91. Decode Ways solution to add code to handle '*' case.
  // Same idea to use bottom-up DP to resolve this issue.
  //

  if (s[0] == '0') {
    return 0;
  }

  Len = strlen (s);
  Dp = calloc (Len + 1, sizeof (long long));
  Dp[0] = 1;
  Dp[1] = s[0] == '*' ? 9 : 1;
  for (Index = 2; Index <= Len; Index++) {
    First  = s[Index - 2];
    Second = s[Index - 1];
    if (Second == '*') {
      Dp[Index] = 9 * Dp[Index -1];
    } else {
      if (Second != '0') {
        Dp[Index] = Dp[Index -1];
      }
    }
    if (First == '*') {
      if (Second == '*') {
        Dp[Index] += (9 + 6) * Dp[Index - 2];
      } else if (Second <= '6') {
        Dp[Index] += 2 * Dp[Index - 2];
      } else {
        Dp[Index] += Dp[Index - 2];
      }
    } else {
      if (Second == '*') {
        if (First == '1') {
          Dp[Index] += 9 * Dp[Index - 2];
        } else if (First == '2') {
          Dp[Index] += 6 * Dp[Index - 2];
        }
      } else {
        if (First == '1' || (First == '2' && Second <= '6')) {
          Dp[Index] += Dp[Index - 2];
        }
      }
    }
    Dp[Index] %= 1000000007;
  }
  Result = Dp[Len];
  free(Dp);
  return Result;
}
//
// Example 1:
//
// Input: s = "*"
// Output: 9
// Explanation: The encoded message can represent any of the encoded messages "1", "2", "3", "4", "5", "6", "7", "8", or "9".
// Each of these can be decoded to the strings "A", "B", "C", "D", "E", "F", "G", "H", and "I" respectively.
// Hence, there are a total of 9 ways to decode "*".
// Example 2:
//
// Input: s = "1*"
// Output: 18
// Explanation: The encoded message can represent any of the encoded messages "11", "12", "13", "14", "15", "16", "17", "18", or "19".
// Each of these encoded messages have 2 ways to be decoded (e.g. "11" can be decoded to "AA" or "K").
// Hence, there are a total of 9 * 2 = 18 ways to decode "1*".
// Example 3:
//
// Input: s = "2*"
// Output: 15
// Explanation: The encoded message can represent any of the encoded messages "21", "22", "23", "24", "25", "26", "27", "28", or "29".
// "21", "22", "23", "24", "25", and "26" have 2 ways of being decoded, but "27", "28", and "29" only have 1 way.
// Hence, there are a total of (6 * 2) + (3 * 1) = 12 + 3 = 15 ways to decode "2*".
//
void
main (
  void
  )
{
  printf ("numDecodings is %d\n", numDecodings("27"));     // 1
  printf ("numDecodings is %d\n", numDecodings("12"));     // 2
  printf ("numDecodings is %d\n", numDecodings("123"));    // 3
  printf ("numDecodings is %d\n", numDecodings("12209"));  // 2
  printf ("numDecodings is %d\n", numDecodings("12309"));  // 0
  printf ("numDecodings is %d\n", numDecodings("*"));      // 9
  printf ("numDecodings is %d\n", numDecodings("1*"));     // 18
  printf ("numDecodings is %d\n", numDecodings("2*"));     // 15
  printf ("numDecodings is %d\n", numDecodings("**"));     // 96
}


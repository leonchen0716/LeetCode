#include <stdio.h>
#include <stdbool.h>

#if 0
int memo[101][101];
bool InterleaveHelper(char * s1, char * s2, char * s3, char * Orgs1, char * Orgs2){
  bool Ret;

  if (*s1 == 0 && *s2 == 0 && *s3 == 0) {
    return true;
  }
  if (memo[s1 - Orgs1][s2 - Orgs2] != -1) {
    return memo[s1 - Orgs1][s2 - Orgs2];
  }
  if (*s1 == *s3) {
    Ret = InterleaveHelper(s1 + 1, s2, s3 + 1, Orgs1, Orgs2);
    memo[s1 + 1 - Orgs1][s2 - Orgs2] = Ret ? 1 : 0;
    if (Ret) {
      return true;
    }
  }
  if (*s2 == *s3) {
    Ret = InterleaveHelper(s1, s2 + 1, s3 + 1, Orgs1, Orgs2);
    memo[s1 - Orgs1][s2 + 1 - Orgs2] = Ret ? 1 : 0;
    if (Ret) {
      return true;
    }
  }
  return false;
}
//
// Given strings s1, s2, and s3, find whether s3 is formed by an interleaving of s1 and s2.
//
// An interleaving of two strings s and t is a configuration where they are divided into non-empty substrings such that:
//
// s = s1 + s2 + ... + sn
// t = t1 + t2 + ... + tm
// |n - m| <= 1
// The interleaving is s1 + t1 + s2 + t2 + s3 + t3 + ... or t1 + s1 + t2 + s2 + t3 + s3 + ...
// Note: a + b is the concatenation of strings a and b.
//
// Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
// Output: true
//
// Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbbaccc"
// Output: false
//
//
// As expected, using brute force will cause "Time Limit Exceeded".
// Adding dynamic programing method to record the result and it
// can reduce unnecessary invocation.
//

bool isInterleave (char * s1, char * s2, char * s3){
  int  Row;
  int  Col;

  if (strlen (s1) + strlen (s2) != strlen (s3)) {
    return false;
  }
  for (Row = 0; Row < 101; Row++) {
    for (Col = 0; Col < 101; Col++) {
      memo[Row][Col] = -1;
    }
  }

  return InterleaveHelper (s1, s2, s3, s1, s2);
}
#endif
//
//  Usign example below with a picture to describe DP algorithm
//   S1     S2       S3
//  "cba"  "ab"   "acbab"
//
//  Dp array to describe this
//  Row  len of S2 + 1 and  Col len of S1 + 1 and [0][0] to 1 to indicate
//  S1 = "", S2 = "", S3 = "" case.
//
//  Set [0][0] to 1     init col 0           init Row 0
//                      S3[0] == S2[0]
//  1  x  x  x          1  x  x  x           1  0  0  0
//  x  x  x  x  ----->  1  x  x  x  ------>  1  x  x  x     ---->
//  x  x  x  x          0  x  x  x           0  x  x  x
//
//  [1][0] == 1 &&      [1][1] == 1 &&       [1][2] == 1 &&
//  S3[1] == S1[0]      S3[2] == S1[1]       S3[3] == S1[2]
//  1  0  0  0          1  0  0  0           1  0  0  0
//  1  1  x  x  ----->  1  1  1  x  ------>  1  1  1  1     ---->
//  0  x  x  x          0  x  x  x           0  x  x  x
//
//  [1][1] == 1 &&      S3[3] != S1[2] &&    [1][3] == 1 &&
//  S3[2] == S2[1]      S3[3] != S2[1]       S3[4] == S2[1]
//  1  0  0  0          1  0  0  0           1  0  0  0
//  1  1  1  1  ----->  1  1  1  1  ------>  1  1  1  1
//  0  1  x  x          0  1  0  x           0  1  0  1
//

bool memo[101][101];
//
// Given strings s1, s2, and s3, find whether s3 is formed by an interleaving of s1 and s2.
//
// An interleaving of two strings s and t is a configuration where s and t are divided into n and m
// substrings
//  respectively, such that:
//
// s = s1 + s2 + ... + sn
// t = t1 + t2 + ... + tm
// |n - m| <= 1
// The interleaving is s1 + t1 + s2 + t2 + s3 + t3 + ... or t1 + s1 + t2 + s2 + t3 + s3 + ...
// Note: a + b is the concatenation of strings a and b.
//
//
// As expected, using brute force will cause "Time Limit Exceeded".
// Adding dynamic programing method to record the result and it
// can reduce unnecessary invocation.
//
// Runtime 3 ms
// Beats 53.06% of users with C
// Memory 5.36 MB
// Beats 97.28% of users with C
//
bool isInterleave (char * s1, char * s2, char * s3){
  int  Row;
  int  Col;
  int  Len1 = strlen (s1);
  int  Len2 = strlen (s2);
  int  Len3 = strlen (s3);

  if (Len1 + Len2 != Len3) {
    return false;
  }
  memo[0][0] = true;

  for (Col = 1; Col <= Len1; Col++) {
    memo[0][Col] = (s1[Col - 1] == s3[Col - 1] && memo[0][Col - 1]);
  }
  for (Row = 1; Row <= Len2; Row++) {
    memo[Row][0] = (s2[Row - 1] == s3[Row - 1] && memo[Row - 1][0]);
  }
  for (Row = 1; Row <= Len2; Row++) {
    for (Col = 1; Col <= Len1; Col++) {
      memo[Row][Col] = (s2[Row - 1] == s3[Row + Col- 1] && memo[Row - 1][Col]) ||
                       (s1[Col - 1] == s3[Row + Col- 1] && memo[Row][Col - 1]) ;
    }
  }
  return memo[Len2][Len1];
}


int
main (
  void
  )
{
  char *s1 = "abababababababababababababababababababababababababababababababababababababababababababababababababbb";
  char *s2 = "babababababababababababababababababababababababababababababababababababababababababababababababaaaba";
  char *s3 = "abababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababababbb";

  printf ("The test result is %s\n", isInterleave ("aabcc", "dbbca", "aadbbcbcac") ? "True" : "False");
  printf ("The test result is %s\n", isInterleave ("aabcc", "dbbca", "aadbbbaccc") ? "True" : "False");
  printf ("The test result is %s\n", isInterleave ("", "", "") ? "True" : "False");
  printf ("The test result is %s\n", isInterleave (s1, s2, s3) ? "True" : "False");
  return 0;
}
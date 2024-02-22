#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

//
// ======================="Time Limit Exceeded" solution start==============================
//
//#define  LOWER_CASE_COUNT  26
////
//// Now, the recursion solution will have "Time Limit Exceeded"
//// error, need think how to cache the result by using DP
//// dynamic programing.
////
//bool ScrambleHelper(char * s1, char * s2, int Len) {
//  int Alphabets[LOWER_CASE_COUNT] = {0};
//  int Index;
//
//  if (strncmp (s1, s2, Len) == 0) {
//    return true;
//  }
//
//  for (Index = 0; Index < Len; Index++) {
//    Alphabets[s1[Index] -'a']++;
//    Alphabets[s2[Index] -'a']--;
//  }
//  for (Index = 0; Index < LOWER_CASE_COUNT; Index++) {
//    if (Alphabets[Index] != 0) {
//      return false;
//    }
//  }
//
//  for (Index = 1; Index < Len; Index++) {
//    if (ScrambleHelper (s1, s2, Index) && ScrambleHelper (s1 + Index, s2 + Index, Len - Index)) {
//      return true;
//    }
//    if (ScrambleHelper (s1, s2 + Len - Index, Index) && ScrambleHelper (s1 + Index, s2, Len - Index)) {
//      return true;
//    }
//  }
//
//  return false;
//}
//
////
//// We can scramble a string s to get a string t using the following algorithm:
////
//// If the length of the string is 1, stop.
//// If the length of the string is > 1, do the following:
//// Split the string into two non-empty substrings at a random index, i.e., if the string is s,
//// divide it to x and y where s = x + y.
//// Randomly decide to swap the two substrings or to keep them in the same order. i.e., after this step,
//// s may become s = x + y or s = y + x.
//// Apply step 1 recursively on each of the two substrings x and y.
//// Given two strings s1 and s2 of the same length, return true if s2 is a scrambled string of s1, otherwise,
//// return false.
////
////
//// Input: s1 = "great", s2 = "rgeat"
//// Output: true
//// Explanation: One possible scenario applied on s1 is:
//// "great" --> "gr/eat" // divide at random index.
//// "gr/eat" --> "gr/eat" // random decision is not to swap the two substrings and keep them in order.
//// "gr/eat" --> "g/r / e/at" // apply the same algorithm recursively on both substrings. divide at ranom index each of them.
//// "g/r / e/at" --> "r/g / e/at" // random decision was to swap the first substring and to keep the second substring in the same order.
//// "r/g / e/at" --> "r/g / e/ a/t" // again apply the algorithm recursively, divide "at" to "a/t".
//// "r/g / e/ a/t" --> "r/g / e/ a/t" // random decision is to keep both substrings in the same order.
//// The algorithm stops now and the result string is "rgeat" which is s2.
//// As there is one possible scenario that led s1 to be scrambled to s2, we return true.
////
////Input: s1 = "abcde", s2 = "caebd"
////Output: false
////
////
//
//bool isScramble(char * s1, char * s2){
//
//  if (strlen (s1) != strlen (s2)) {
//    return false;
//  }
//
//  return ScrambleHelper (s1, s2, strlen (s1));
//}

//
// ======================="Time Limit Exceeded" solution End==============================
//


#define  LOWER_CASE_COUNT  26
//
// Now, the recursion solution will have "Time Limit Exceeded"
// error, need think how to cache the result by using DP
// dynamic programing. Solution below fix this issue.
//
bool ScrambleHelper(char * OrgS1, char * OrgS2, char * s1, char * s2,int OrgLen, int Len, char *Dp) {
  int S1Start[LOWER_CASE_COUNT] = {0};
  int S2Start[LOWER_CASE_COUNT] = {0};
  int S2End[LOWER_CASE_COUNT] = {0};
  int Index;
  int SIndex;
  char *Flag;

  Flag = &Dp[(s1 - OrgS1) * OrgLen * OrgLen + (s2 - OrgS2) * OrgLen + Len];

  //
  // Check the recorded result to prevent from redundant check.
  //
  if (*Flag != -1) {
    return *Flag;
  }
  if (strncmp (s1, s2, Len) == 0) {
    return *Flag = 1;
  }

  for (Index = 1; Index < Len; Index++) {
    S1Start[s1[Index - 1] -'a']++;
    S2Start[s2[Index - 1] -'a']++;
    //
    // To prevent from redundant invocation, check the alphabets count before calling function.
    //
    if (memcmp (S1Start, S2Start, sizeof (S1Start)) == 0) {
      if (ScrambleHelper (OrgS1, OrgS2, s1,         s2,         OrgLen, Index,       Dp) &&
          ScrambleHelper (OrgS1, OrgS2, s1 + Index, s2 + Index, OrgLen, Len - Index, Dp)) {
        return *Flag = 1;
      }
    }
    S2End[s2[Len - Index] -'a']++;
    if (memcmp (S1Start, S2End, sizeof (S1Start)) == 0) {
      if (ScrambleHelper (OrgS1, OrgS2, s1,         s2 + Len - Index, OrgLen, Index,       Dp)  &&
          ScrambleHelper (OrgS1, OrgS2, s1 + Index, s2,               OrgLen, Len - Index, Dp)) {
        return *Flag = 1;
      }
    }
  }

  return *Flag = 0;
}

//
// We can scramble a string s to get a string t using the following algorithm:
//
// If the length of the string is 1, stop.
// If the length of the string is > 1, do the following:
// Split the string into two non-empty substrings at a random index, i.e., if the string is s,
// divide it to x and y where s = x + y.
// Randomly decide to swap the two substrings or to keep them in the same order. i.e., after this step,
// s may become s = x + y or s = y + x.
// Apply step 1 recursively on each of the two substrings x and y.
// Given two strings s1 and s2 of the same length, return true if s2 is a scrambled string of s1, otherwise,
// return false.
//
//
// Input: s1 = "great", s2 = "rgeat"
// Output: true
// Explanation: One possible scenario applied on s1 is:
// "great" --> "gr/eat" // divide at random index.
// "gr/eat" --> "gr/eat" // random decision is not to swap the two substrings and keep them in order.
// "gr/eat" --> "g/r / e/at" // apply the same algorithm recursively on both substrings. divide at ranom index each of them.
// "g/r / e/at" --> "r/g / e/at" // random decision was to swap the first substring and to keep the second substring in the same order.
// "r/g / e/at" --> "r/g / e/ a/t" // again apply the algorithm recursively, divide "at" to "a/t".
// "r/g / e/ a/t" --> "r/g / e/ a/t" // random decision is to keep both substrings in the same order.
// The algorithm stops now and the result string is "rgeat" which is s2.
// As there is one possible scenario that led s1 to be scrambled to s2, we return true.
//
//Input: s1 = "abcde", s2 = "caebd"
//Output: false
//
//

bool isScramble(char * s1, char * s2){

  char  *Dp;
  int   Len;
  int   Result;
  int   Alphabets[LOWER_CASE_COUNT] = {0};
  int   Index;

  if (strlen (s1) != strlen (s2)) {
    return false;
  }
  Len = strlen (s1);
  for (Index = 0; Index < Len; Index++) {
    Alphabets[s1[Index] -'a']++;
    Alphabets[s2[Index] -'a']--;
  }
  for (Index = 0; Index < LOWER_CASE_COUNT; Index++) {
    if (Alphabets[Index] != 0) {
      return false;
    }
  }

  Dp = (char *)malloc ((Len + 1)* (Len + 1) * (Len + 1) * sizeof (char));
  memset (Dp, - 1, (Len + 1) * (Len + 1) * (Len + 1));

  Result =  (bool)(ScrambleHelper (s1, s2, s1, s2, Len, Len, Dp) == 1);
  free (Dp);
  return Result;
}

void
main (
  void
  )
{
  printf ("Is scrambe string ? %s\n", isScramble ("great", "rgeat") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("abcde", "caebd") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("a", "a") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("abc", "bca") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("great", "rtage") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("eebaacbcbcadaaedceaaacadccd", "eadcaacabaddaceacbceaabeccd") ? "True" : "False");
  printf ("Is scrambe string ? %s\n", isScramble ("ab", "aa") ? "True" : "False");
}
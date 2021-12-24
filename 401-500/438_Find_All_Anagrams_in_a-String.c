#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

bool IsMatch (int *Buffer) {
  int  Index;

  for (Index = 'a'; Index <= 'z'; Index++) {
    if (Buffer[Index] != 0) {
      return false;
    }
  }
  return true;
}

//
//
// Given two strings s and p, return an array of all the start indices of
// p's anagrams in s. You may return the answer in any order.
//
// An Anagram is a word or phrase formed by rearranging the letters of a
// different word or phrase, typically using all the original letters exactly
// once.
//
int* findAnagrams(char * s, char * p, int* returnSize){
  int  LenS;
  int  LenP;
  int  *ReturnBffer;
  int  Used;
  int  Characters[128];
  int  Index;


  LenS = strlen (s);
  LenP = strlen (p);
  if (LenS < LenP) {
    *returnSize = 0;
    return NULL;
  }
  ReturnBffer = malloc ((LenS - LenP + 1) * sizeof (int));
  for (Index = 'a'; Index <= 'z'; Index++) {
    Characters[Index] = 0;
  }
  while (*p != 0) {
    Characters[*p]++;
    p++;
  }

  for (Index = 0; Index < LenP; Index++) {
    Characters[s[Index]]--;
  }
  Used = 0;
  for (Index = LenP; Index < LenS; Index++) {
    if (IsMatch (Characters)) {
      ReturnBffer[Used++] = Index - LenP;
    }
    Characters[s[Index]]--;
    Characters[s[Index - LenP]]++;
  }
  if (IsMatch (Characters)) {
    ReturnBffer[Used++] = Index - LenP;
  }
  *returnSize = Used;

  return ReturnBffer;
}
//
// Example 1:
//
// Input: s = "cbaebabacd", p = "abc"
// Output: [0,6]
// Explanation:
// The substring with start index = 0 is "cba", which is an anagram of "abc".
// The substring with start index = 6 is "bac", which is an anagram of "abc".
// Example 2:
//
// Input: s = "abab", p = "ab"
// Output: [0,1,2]
// Explanation:
// The substring with start index = 0 is "ab", which is an anagram of "ab".
// The substring with start index = 1 is "ba", which is an anagram of "ab".
// The substring with start index = 2 is "ab", which is an anagram of "ab".
//
void
main (
  void
  )
{
  int *ReturnBuffer;
  int ReturnSize;

  ReturnBuffer = findAnagrams ("cbaebabacd", "abc", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = findAnagrams ("abab", "ab", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}

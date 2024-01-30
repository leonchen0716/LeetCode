#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


PrintAvailalble (bool *Available) {

  printf ("\n print available....\n");

  int Index;

  for (Index = 0; Index < 0x40; Index++) {
    if (Available[Index]) {
      printf ("\n  %c is available.",  Index + 'A');
    }
  }
  printf ("\n");
}

PrintCharIndex (bool *Available, int *CharIndex) {

  printf ("\n print available....\n");

  int Index;

  for (Index = 0; Index < 0x40; Index++) {
    if (Available[Index]) {
      printf ("\n  The %c Index is %d.",  Index + 'A', CharIndex[Index]);
    }
  }
  printf ("\n");
}

#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

int cmp(const void *a, const void *b)
{
 return *(char *)a - *(char *)b;
}

//
// Given two strings s and t of lengths m and n respectively, return the minimum window substring
// of s such that every character in t (including duplicates) is included in the window. If there
// is no such substring, return the empty string "".
//
// The testcases will be generated such that the answer is unique.
//
// A substring is a contiguous sequence of characters within the string.
//
// Input: s = "ADOBECODEBANC", t = "ABC"
// Output: "BANC"
// Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from string t.
//
char * minWindow(char * s, char * t){

  bool Available[0x40] = {0};
  int CharIndex[0x40] = {0};
  int LenS;
  int LenT;
  int MinCharIndex;
  int MinCharCount;
  int MaxCharCountThisIndex;
  int SIndex;
  int TIndex;
  int Index;
  int Start;
  bool Found;
  char *ReturnStr;

  LenS = strlen (s);
  LenT = strlen (t);
  ReturnStr = calloc (LenT + 1, sizeof (char));
  strcpy (ReturnStr, t);
  t = ReturnStr;
  qsort (t, LenT, sizeof (char), cmp);

  Found = false;
  TIndex                = 0;
  MaxCharCountThisIndex = 0;
  for (SIndex = 0; SIndex < LenS; SIndex++) {
    if (s[SIndex] != t[TIndex]) {
      continue;
    }
    if (t[TIndex] != t[TIndex + 1]) {
      Available[t[TIndex] - 'A'] = true;
      CharIndex[t[TIndex] - 'A'] = SIndex;
      if (MaxCharCountThisIndex < SIndex + 1) {
        MaxCharCountThisIndex = SIndex + 1;
      }
      SIndex = -1;
    }
    TIndex++;
    if (t[TIndex] == 0) {
      Found = true;
      break;
    }
  }
  if (!Found) {
    ReturnStr = calloc (1, sizeof (char));
    return ReturnStr;
  }
  MinCharIndex = 0;
  MinCharCount = MaxCharCountThisIndex;
  Found = true;
//  PrintCharIndex (Available, CharIndex);
  for (SIndex = 1; SIndex < LenS; SIndex++) {
    if (Available[s[SIndex - 1] - 'A']) {
      Start = SIndex;
      if (CharIndex[s[SIndex - 1] - 'A'] >= SIndex) {
        Start = CharIndex[s[SIndex - 1] - 'A'] + 1;
      }
      Found = false;
      for (Index = Start; Index < LenS; Index++) {
        if (s[SIndex - 1] ==  s[Index]) {
          CharIndex[s[SIndex - 1] - 'A'] = Index;
          Found = true;
          break;
        }
      }
      if (!Found) {
        break;
      }
//      PrintCharIndex (Available, CharIndex);
      MaxCharCountThisIndex = MAX (MaxCharCountThisIndex - 1, Index - SIndex + 1);
    } else {
      MaxCharCountThisIndex--;
    }
    if (MinCharCount > MaxCharCountThisIndex) {
      MinCharCount = MaxCharCountThisIndex;
      MinCharIndex = SIndex;
    }
//    PrintCharIndex (Available, CharIndex);
  }
  ReturnStr = calloc (MinCharCount + 1, sizeof (char));
  memcpy (ReturnStr, &s[MinCharIndex], MinCharCount);
//  printf ("The MinCharCount is %d and MinCharIndex is %d\n", MinCharCount, MinCharIndex);
//  PrintAvailalble (Available);
//  PrintCharIndex (Available, CharIndex);

  return ReturnStr;
}
#endif

//
// Given two strings s and t of lengths m and n respectively, return the minimum window substring
// of s such that every character in t (including duplicates) is included in the window. If there
// is no such substring, return the empty string "".
//
// The testcases will be generated such that the answer is unique.
//
// A substring is a contiguous sequence of characters within the string.
//
// Input: s = "ADOBECODEBANC", t = "ABC"
// Output: "BANC"
// Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from string t.
//
// Runtime
// 6
// ms
// Beats
// 52.79%
// of users with C
// Memory
// 6.36
// MB
// Beats
// 92.39%
// of users with C
//
char * minWindow(char * s, char * t){
  int  CharTable[128] = {0};
  int  Lent;
  int  Index;
  int  Left;
  int  Right;
  int  StartIndex;
  int  Count;
  int  Min;
  char *ReturnStr;

  Min = INT_MAX;
  //
  // Fill characters count to characters table.
  //
  Lent = strlen (t);
  for (Index = 0; Index < Lent; Index++) {
    CharTable[t[Index]]++;
  }

  Count = 0;
  Left  = 0;
  for (Right = 0; s[Right] != 0; Right++) {
    //
    // decrease character count and add count if the character in table.
    //
    CharTable[s[Right]]--;
    if (CharTable[s[Right]] >= 0) {
      Count++;
    }

    //
    // Once all of the characters in table is found, try to find the minimum length.
    //
    while (Count == Lent) {
      CharTable[s[Left]]++;
      if (CharTable[s[Left]] > 0) {
        if (Right - Left + 1 < Min) {
          Min = Right - Left + 1;
          StartIndex = Left;
        }
        Count--;
      }
      Left++;
    }
  }
  //
  // Generate sub string
  //
  if (Min == INT_MAX) {
    ReturnStr = calloc (1, sizeof (char));
  } else {
    ReturnStr = calloc (1, Min + 1);
    memcpy (ReturnStr, &s[StartIndex], Min);
  }
  return ReturnStr;
}

void main(void) {

//  minWindow ("ADOBECODEBANC", "ABCA");
  //
  // will be BANC
  //
  printf ("The string is %s\n", minWindow ("ADOBECODEBANC", "ABCA"));
  printf ("The string is %s\n", minWindow ("a", "aa"));
  printf ("The string is %s\n", minWindow ("a", "a"));
  printf ("The string is %s\n", minWindow ("aa", "a"));
  printf ("The string is %s\n", minWindow ("aab", "ab"));
  printf ("The string is %s\n", minWindow ("aac", "aaca"));
  printf ("The string is %s\n", minWindow ("bdab", "ab"));
  printf ("The string is %s\n", minWindow ("aa", "aa"));
}


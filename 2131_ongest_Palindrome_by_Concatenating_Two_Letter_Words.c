#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#include "uthash.h"

#if 0
typedef struct {
  int            Id;
  int            Cnt;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


HASH_DATA * AddValue (int Value) {
  HASH_DATA *Data;
  if(FindValue(Value) == NULL){
     Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id  = Value;
     Data->Cnt = 1;
     HASH_ADD_INT(t, Id, Data);
  }
  return Data;
}

//
// You are given an array of strings words. Each element of words consists of two lowercase English letters.
//
// Create the longest possible palindrome by selecting some elements from words and concatenating them in any order.
// Each element can be selected at most once.
//
// Return the length of the longest palindrome that you can create. If it is impossible to create any palindrome, return 0.
//
// A palindrome is a string that reads the same forward and backward.
//
// Constraints:
//
// 1 <= words.length <= 10^5
// words[i].length == 2
// words[i] consists of lowercase English letters.
//
// Runtime 84    ms  Beats  28.57%
// Memory  53.25 MB  Beats  -%
//
// Using hash table to do this by my intuition.
//
int longestPalindrome(char** words, int wordsSize) {
  int         Index;
  int         Value;
  int         ReverValule;
  bool        Same;
  int         TwoSame;
  int         OneSame;
  int         Pair;
  HASH_DATA   *Data;
  HASH_DATA   *ReverData;
  int         Total;


  t       = NULL;
  OneSame = 0;
  TwoSame = 0;
  Pair    = 0;
  for (Index = 0; Index < wordsSize; Index++) {
    Same = (bool)(words[Index][0] == words[Index][1]);
    Value       = (words[Index][1] << 8) + words[Index][0];
    ReverValule = (words[Index][0] << 8) + words[Index][1];
    Data = FindValue (Value);
    if (Data == NULL) {
      Data = AddValue (Value);
    } else {
      Data->Cnt++;
    }
    if (Same) {
      if ((Data->Cnt & 1) == 1) {
        OneSame++;
      } else {
        OneSame--;
        TwoSame++;
      }
    } else {
      ReverData = FindValue (ReverValule);
      if (ReverData != NULL && ReverData->Cnt > 0) {
        Data->Cnt--;
        ReverData->Cnt--;
        Pair++;
      }
    }
  }

  Total = (Pair + TwoSame) * 4;
  if (OneSame != 0) {
    Total += 2;
  }
  return Total;
}

#endif
//
// You are given an array of strings words. Each element of words consists of two lowercase English letters.
//
// Create the longest possible palindrome by selecting some elements from words and concatenating them in any order.
// Each element can be selected at most once.
//
// Return the length of the longest palindrome that you can create. If it is impossible to create any palindrome, return 0.
//
// A palindrome is a string that reads the same forward and backward.
//
// Constraints:
//
// 1 <= words.length <= 10^5
// words[i].length == 2
// words[i] consists of lowercase English letters.
//
// Runtime 84    ms  Beats  28.57%
// Memory  53.25 MB  Beats  -%
//
// Using hash table to do this by my intuition.
//
int longestPalindrome(char** words, int wordsSize) {
  int Record[26][26] = {0};
  int Char0;
  int Char1;
  int Index;
  int Result;

  Result = 0;
  for (Index = 0; Index < wordsSize; Index++) {
    Char0 = words[Index][0] - 'a';
    Char1 = words[Index][1] - 'a';
    if (Record[Char1][Char0] != 0) {
     Record[Char1][Char0]--;
     Result += 4;
    } else {
      Record[Char0][Char1]++;
    }
  }
  for (Index = 0; Index < 26; Index++) {
    if (Record[Index][Index] != 0) {
      Result += 2;
      break;
    }
  }
  return Result;
}



void
main (
  void
  )
{
  char *words1[3] = {"lc","cl","gg"};
  char *words2[6] = {"ab","ty","yt","lc","cl","ab"};
  char *words3[3] = {"cc","ll","xx"};
  char *words4[14] = {"dd","aa","bb","dd","aa","dd","bb","dd","aa","cc","bb","cc","dd","cc"};
  int   Result;
  //
  // Example 1:
  //
  // Input: words = ["lc","cl","gg"]
  // Output: 6
  // Explanation: One longest palindrome is "lc" + "gg" + "cl" = "lcggcl", of length 6.
  // Note that "clgglc" is another longest palindrome that can be created.
  // Example 2:
  //
  // Input: words = ["ab","ty","yt","lc","cl","ab"]
  // Output: 8
  // Explanation: One longest palindrome is "ty" + "lc" + "cl" + "yt" = "tylcclyt", of length 8.
  // Note that "lcyttycl" is another longest palindrome that can be created.
  // Example 3:
  //
  // Input: words = ["cc","ll","xx"]
  // Output: 2
  // Explanation: One longest palindrome is "cc", of length 2.
  // Note that "ll" is another longest palindrome that can be created, and so is "xx".
  //

  Result = longestPalindrome (words1, sizeof (words1) / sizeof (char *));
  if (Result == 6) {
    printf ("The longestPalindrome () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected longestPalindrome () is %d but it is %d. The test result is failed\n", 6, Result);
  }

  Result = longestPalindrome (words2, sizeof (words2) / sizeof (char *));
  if (Result == 8) {
    printf ("The longestPalindrome () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected longestPalindrome () is %d but it is %d. The test result is failed\n", 8, Result);
  }

  Result = longestPalindrome (words3, sizeof (words3) / sizeof (char *));
  if (Result == 2) {
    printf ("The longestPalindrome () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected longestPalindrome () is %d but it is %d. The test result is failed\n", 2, Result);
  }
  Result = longestPalindrome (words4, sizeof (words4) / sizeof (char *));
  if (Result == 22) {
    printf ("The longestPalindrome () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected longestPalindrome () is %d but it is %d. The test result is failed\n", 22, Result);
  }
}
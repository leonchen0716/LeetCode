#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
int GetMaxValue (char* Left, char* Right, int x, int y, int NumOfA, int NumOfB) {
  int  TotalCnt;
  int  XCnt;
  int  YCnt;
  int  ACntNeedFound;
  int  BCntNeedFound;

  TotalCnt = NumOfA < NumOfB ? NumOfA : NumOfB;
  XCnt = 0;
  YCnt = 0;
  ACntNeedFound = 0;
  BCntNeedFound = 0;
  while (Left != Right && NumOfA - ACntNeedFound > 0 && NumOfB - BCntNeedFound > 0) {
    if (x >= y) {
      if (*Left == 'b') {
        Left++;
        NumOfB--;
        if (BCntNeedFound > 0) {
          BCntNeedFound--;
        }
      } else {
        //
        // 'ab' case: find 'a' and it must have a 'b' to make 'ab'
        //
        Left++;
        NumOfA--;
        BCntNeedFound++;
        XCnt++;
      }
    } else {
      if (*Left == 'a') {
        Left++;
        NumOfA--;
        if (ACntNeedFound > 0) {
          ACntNeedFound--;
        }
      } else {
        //
        // 'ba' case: find 'b' and it must have a 'a' to make 'ba'
        //
        Left++;
        NumOfB--;
        ACntNeedFound++;
        YCnt++;
      }
    }
  }
  if (x >= y) {
    YCnt = TotalCnt - XCnt;
  } else {
    XCnt = TotalCnt - YCnt;
  }
  return  x * XCnt + y * YCnt;
}

//
// You are given a string s and two integers x and y. You can perform two types of operations any number of times.
//
// Remove substring "ab" and gain x points.
// For example, when removing "ab" from "cabxbae" it becomes "cxbae".
// Remove substring "ba" and gain y points.
// For example, when removing "ba" from "cabxbae" it becomes "cabxe".
// Return the maximum points you can gain after applying the above operations on s.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// 1 <= x, y <= 10^4
// s consists of lowercase English letters.
//
// Runtime 11    ms  Beats  100.00%
// Memory  11.02 MB  Beats 94.90%
//
//
int maximumGain(char* s, int x, int y) {
  char *Right;
  char *Left;
  int  NumOfA;
  int  NumOfB;
  int  Result;

  //
  // The idea is using sliding widnow to do this.
  // If we want to find 'ab' or 'ba' in a string, it must be a string every character is a or b.
  // Once we find it, using sliding window + Greey to find the count of larger number as many as possible.
  // And the count of smaller number is TotalCnt - Cnt.
  // Introduce GetMaxValue () to hanle this process.
  // Note: I am so surprise most of solutions use stack to do this......
  //
  Result = 0;
  NumOfA = 0;
  NumOfB = 0;
  for (Right = s, Left = s; *Right != 0; Right++) {
    if ((NumOfA != 0 || NumOfB != 0) && *Right != 'a' && *Right != 'b') {
      Result += GetMaxValue (Left, Right, x, y, NumOfA, NumOfB);
      NumOfA = 0;
      NumOfB = 0;
      Left = Right + 1;
    } else if (*Right == 'a') {
      NumOfA++;
    } else if (*Right == 'b') {
      NumOfB++;
    } else {
      Left = Right + 1;
    }
  }
  if ((NumOfA != 0 || NumOfB != 0) && *Right != 'a' && *Right != 'b') {
    Result += GetMaxValue (Left, Right, x, y, NumOfA, NumOfB);
  }
  return Result;
}
#endif


char * GreedyRemove (char* s, int *Removed, char a, char b) {
  int  DeleteItems;
  int  Left;
  int  Right;

  Left = 0;
  DeleteItems = 0;
  for (Right = 0; s[Right] != 0; Right++) {
    if (s[Right] == b && Left > 0 && s[Left - 1] == a) {
      DeleteItems += 2;
      Left--;
    } else {
      s[Left] = s[Right];
      Left++;
    }
  }
  s[Left] = 0;
  *Removed = DeleteItems;
  return s;
}

//
// You are given a string s and two integers x and y. You can perform two types of operations any number of times.
//
// Remove substring "ab" and gain x points.
// For example, when removing "ab" from "cabxbae" it becomes "cxbae".
// Remove substring "ba" and gain y points.
// For example, when removing "ba" from "cabxbae" it becomes "cabxe".
// Return the maximum points you can gain after applying the above operations on s.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// 1 <= x, y <= 10^4
// s consists of lowercase English letters.
//
// Runtime 17    ms  Beats  92.86%
// Memory  11.02 MB  Beats  94.90%
//
//
//
int maximumGain(char* s, int x, int y) {
  int  RemoveItems;
  int  Result;

  //
  // Using stack + greedy.
  // Remove larger value first and then try to remove smaller later.
  //
  Result = 0;
  if (x > y) {
    s = GreedyRemove (s, &RemoveItems, 'a', 'b');
    Result += (RemoveItems / 2) * x;
    s = GreedyRemove (s, &RemoveItems, 'b', 'a');
    Result += (RemoveItems / 2) * y;
  } else {
    s = GreedyRemove (s, &RemoveItems, 'b', 'a');
    Result += (RemoveItems / 2) * y;
    s = GreedyRemove (s, &RemoveItems, 'a', 'b');
    Result += (RemoveItems / 2) * x;
  }
  return Result;
}

int
main (
  void
  )
{
  char *str1 = "cdbcbbaaabab";
  char *str2 = "aabbaaxybbaabb";
  char *str3 = "cbaabwbbbabbwaaq";
  char *str4 = "akbacbababaabtbxahbebazbbaaabbaaabaybbaaablbaalbbabbbbbabbtabkgbbabbbcmairaablabjyabbbbbbbsyaaxaabbauhbbaabbybaaaaablabbaxbabobbaapaaaabbbbbbabtvaababbaralfmsaibabaalbdsaxabhdbiaabaarababbbgaabaaaarobnavrbbpabbbcdaabukbdbbabbaababxlablhawbbbasabrbbvabaaaaaamkabababbcbobbaaabaabaabaabbbbbaaaaiaatabbxbbabbsbbjbabrabbatbgbbbbqabkawqybbbsablraibaxaajabzaaaabbbbbababbbvabaabebaaababwkababbbabqbaaaboabbhbawbvaxbbubbaubaaaabababsbbab";

  int  Result;
  //
  //
  //Example 1:
  //
  //Input: s = "cdbcbbaaabab", x = 4, y = 5
  //Output: 19
  //Explanation:
  //- Remove the "ba" underlined in "cdbcbbaaabab". Now, s = "cdbcbbaaab" and 5 points are added to the score.
  //- Remove the "ab" underlined in "cdbcbbaaab". Now, s = "cdbcbbaa" and 4 points are added to the score.
  //- Remove the "ba" underlined in "cdbcbbaa". Now, s = "cdbcba" and 5 points are added to the score.
  //- Remove the "ba" underlined in "cdbcba". Now, s = "cdbc" and 5 points are added to the score.
  //Total score = 5 + 4 + 5 + 5 = 19.
  //Example 2:
  //
  //Input: s = "aabbaaxybbaabb", x = 5, y = 4
  //Output: 20
  //
  //
  printf ("\n\n");




  Result = maximumGain (str1, 4, 5);
  if (Result == 19) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 19, Result);
  }

  Result = maximumGain (str2, 5, 4);
  if (Result == 20) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 20, Result);
  }

  Result = maximumGain (str3, 4074, 9819);
  if (Result == 23712) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 23712, Result);
  }

  Result = maximumGain (str4, 1617, 5916);
  if (Result == 456201) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 456201, Result);
  }

  return 0;
}
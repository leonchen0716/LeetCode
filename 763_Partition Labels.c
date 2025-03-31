#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#if 0
//
// You are given a string s. We want to partition the string into as many parts as
// possible so that each letter appears in at most one part. For example, the string
// "ababcc" can be partitioned into ["abab", "cc"], but partitions such as ["aba", "bcc"]
// or ["ab", "ab", "cc"] are invalid.
//
// Note that the partition is done so that after concatenating all the parts in order,
// the resultant string should be s.
//
// Return a list of integers representing the size of these parts.
//
// 1 <= s.length <= 500
// s consists of lowercase English letters.
//
//Runtime   0    ms        Beats  100.00%
//Memory    9.44 MB        Beats  10.81%
//
int* partitionLabels(char* s, int* returnSize) {
  int  Len;
  int  Record[128] = {0};
  int  Record2[128] = {0};
  int  StartDecrease;
  int  AlreadyZero;
  int  Index;
  int  Start;
  int  Cnt;
  int  *Buffer;


  Len = strlen (s);
  Buffer = malloc (Len * sizeof (int));
  for (Index = 0; Index < Len; Index++){
    Record[s[Index]]++;
    Record2[s[Index]]++;
  }
  Start         = 0;
  Cnt           = 0;
  StartDecrease = 0;
  AlreadyZero   = 0;
  for (Index = 0; Index < Len; Index++) {
    if (Record[s[Index]] == Record2[s[Index]]) {
      StartDecrease++;
    }
    Record[s[Index]]--;
    if (Record[s[Index]] == 0) {
      AlreadyZero++;
      if (StartDecrease == AlreadyZero) {
        Buffer[Cnt++] = Index - Start + 1;
        Start = Index + 1;
      }
    }
  }
  *returnSize = Cnt;
  return Buffer;
}
#endif

//
// You are given a string s. We want to partition the string into as many parts as
// possible so that each letter appears in at most one part. For example, the string
// "ababcc" can be partitioned into ["abab", "cc"], but partitions such as ["aba", "bcc"]
// or ["ab", "ab", "cc"] are invalid.
//
// Note that the partition is done so that after concatenating all the parts in order,
// the resultant string should be s.
//
// Return a list of integers representing the size of these parts.
//
// 1 <= s.length <= 500
//  s consists of lowercase English letters.
// 
// Runtime   0    ms   Beats   100.00%
// Memory    9.15 MB   Beats    50.00%
// 
int* partitionLabels(char* s, int* returnSize) {
  int  Len;
  int  Record[26] = {0};
  int  Index;
  int  Start;
  int  End;
  int  Cnt;
  int  *Buffer;

  //
  // Fill the last character address to record array.
  //
  Len = strlen (s);
  Buffer = malloc (Len * sizeof (int));
  for (Index = 0; Index < Len; Index++){
    Record[s[Index] - 'a'] = Index;

  }
  //
  // If the the last character address equals index, 
  // inidcate all of the characters are in this partition. 
  //
  Cnt   = 0;
  Start = 0;
  End   = 0;
  for (Index = 0; Index < Len; Index++) {
    if (End < Record[s[Index] - 'a']) {
      End = Record[s[Index] - 'a'];
    }
    if (End == Index) {
      Buffer[Cnt++] = End - Start + 1;
      Start = End + 1;
    }    
  }

  *returnSize = Cnt;
  return Buffer;
}



//
// Example 1:
//
// Input: letters = ["c","f","j"], target = "a"
// Output: "c"
// Example 2:
//
// Input: letters = ["c","f","j"], target = "c"
// Output: "f"
// Example 3:
//
// Input: letters = ["c","f","j"], target = "d"
// Output: "f"
//
void
main (
  void
  )
{
  char  *S1 = "ababcbacadefegdehijhklij";
  char  *S2 = "eccbbbbdec";
  int   ReturnSize;
  int   *ReturnBuffer;

  ReturnBuffer = partitionLabels (S1, &ReturnSize);
  if (ReturnSize == 3 && ReturnBuffer[0] == 9 && ReturnBuffer[1] == 7 && ReturnBuffer[2] == 8) {
    printf ("The first test case is passed!\n");
  } else {
    printf ("The return size is %d\n", ReturnSize);
    printf ("The first test case is failed!\n");
  }

  ReturnBuffer = partitionLabels (S2, &ReturnSize);
  if (ReturnSize == 1 && ReturnBuffer[0] == 10) {
    printf ("The second test case is passed!\n");
  } else {
    printf ("The second test case is failed!\n");
  }

}



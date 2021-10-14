#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// 'A' is 0x41, 'C' is 0x43, 'G' is 0x47, 'T' is 0x54
// After coverting. 'A' is 0, 'C' is 1, 'G' is 3 and 'T' is 2.
// not conflict so we can use this easy way to covert character to value.
//
#define  GET_MAP(X) ((X >> 1) & 3)
#define  GET_VALUE(R,X)   ((R[(X / 4)] >> ((X % 4) * 2)) & 3)
#define  SET_VALUE(R,X,V) (R[(X / 4)] = (R[(X / 4)] | (V << ((X % 4) * 2))))

//
// 0x100000 / 4
//
char mRecord[0x40000];
//
// The DNA sequence is composed of a series of nucleotides abbreviated as 'A', 'C', 'G', and 'T'.
//
// For example, "ACGAATTCCG" is a DNA sequence.
// When studying DNA, it is useful to identify repeated sequences within the DNA.
//
// Given a string s that represents a DNA sequence, return all the 10-letter-long sequences (substrings) that occur
// more than once in a DNA molecule. You may return the answer in any order.
//
// Input: s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"
// Output: ["AAAAACCCCC","CCCCCAAAAA"]
//
// Input: s = "AAAAAAAAAAAAA"
// Output: ["AAAAAAAAAA"]
//
char ** findRepeatedDnaSequences(char * s, int* returnSize){
  //
  // 1. Every character must be 'A', 'C', 'G' or 'T', we can use 2 bits to show it.
  // 2 .Every sutbsring is 10-letter long so we can use 2 * 10 = 20 bits contain the value for this string.
  // 3. the value will be from 0 - 0xFFFFF (0x100000 - 1). we only need check the substring appears whether
  //    more than once. we can use 2 bits to store it (for 0, 1, 3)
  //
  int   Len;
  char  **Ret;
  int   Num;
  char  *Str;
  int   StrIndex;
  int   Index;

  Len = strlen (s);
  *returnSize = 0;
  if (Len < 11) {
    return NULL;
  }
  Ret = (char **)malloc ((Len - 10) * sizeof(char *));
  memset (mRecord, 0, sizeof(mRecord));

  Num = 0;
  for (Index = 0; Index < 10; Index++) {
    Num = (Num << 2) | GET_MAP (s[Index]);
  }
  SET_VALUE (mRecord, Num, 1);
  for ( ; Index < Len; Index++) {
    Num = ((Num << 2) | GET_MAP (s[Index])) & 0xFFFFF;
    if (GET_VALUE (mRecord, Num) == 0) {
      SET_VALUE (mRecord, Num, 1);
    } else if (GET_VALUE (mRecord, Num) == 1) {
      SET_VALUE (mRecord, Num, 2);
      Str = malloc (11);
      Ret[(*returnSize)++] = Str;
      for (StrIndex = Index - 9; StrIndex <= Index; StrIndex++) {
        *Str = s[StrIndex];
        Str++;
      }
      *Str = 0;
    }
  }
  return Ret;
}

void PrintStrings (char **RetBuffer, int ReturnSize) {
  int   Index;

  printf ("\n");
  for (Index = 0; Index <  ReturnSize; Index++) {
    printf ("[%d]. %s\n", Index + 1, RetBuffer[Index]);
  }

}

int
main (
  void
)
{
  char *Str1 = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT";
  char *Str2 = "AAAAAAAAAAAAA";
  int  ReturnSize;
  char **RetBuffer;

  RetBuffer = findRepeatedDnaSequences (Str1, &ReturnSize);

  PrintStrings (RetBuffer, ReturnSize);

  RetBuffer = findRepeatedDnaSequences (Str2, &ReturnSize);
  PrintStrings (RetBuffer, ReturnSize);
  return 0;
}
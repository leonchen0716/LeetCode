#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;

//
// You are given a license key represented as a string s that consists of
// only alphanumeric characters and dashes. The string is separated into n + 1
// groups by n dashes. You are also given an integer k.
//
// We want to reformat the string s such that each group contains exactly k characters,
// except for the first group, which could be shorter than k but still must contain at least
// one character. Furthermore, there must be a dash inserted between two groups, and you
// should convert all lowercase letters to uppercase.
//
// Return the reformatted license key.
//
// Runtime: 4 ms
// Memory Usage: 6.5 MB
//
char * licenseKeyFormatting(char * s, int k){
  int    Len;
  char   *ReturnStr;
  int    Count;
  int    Offset;
  int    Left;
  int    Right;
  int    Index;

  //
  // Enhance the algorithm to remove unnecessary revert string.
  //
  Len = strlen (s);
  ReturnStr = malloc (Len * 2 + 1);

  Count = 0;
  Offset = 0;
  for (Index = Len - 1; Index >= 0; Index--) {
    if (s[Index] != '-') {
      ReturnStr[Offset] = s[Index];
      if (ReturnStr[Offset] >= 'a' && ReturnStr[Offset] <= 'z') {
        ReturnStr[Offset] -= 0x020;
      }
      Offset++;
      Count++;
      if (Count == k) {
        ReturnStr[Offset++] = '-';
        Count = 0;
      }
    }
  }
  if (Offset == 0) {
    ReturnStr[0] = 0;
    return  ReturnStr;
  }
  if (ReturnStr[Offset - 1] == '-') {
    Offset--;
  }
  ReturnStr[Offset] = 0;
  Left = 0;
  Right = Offset - 1;

  while (Left < Right) {
    SWAP (ReturnStr[Left], ReturnStr[Right]);
    Left++;
    Right--;
  }

  return ReturnStr;
}
#endif
#if 1
//
// You are given a license key represented as a string s that consists of
// only alphanumeric characters and dashes. The string is separated into n + 1
// groups by n dashes. You are also given an integer k.
//
// We want to reformat the string s such that each group contains exactly k characters,
// except for the first group, which could be shorter than k but still must contain at least
// one character. Furthermore, there must be a dash inserted between two groups, and you
// should convert all lowercase letters to uppercase.
//
// Return the reformatted license key.
//
// Runtime: 9 ms
// Memory Usage: 6.5 MB
//
char * licenseKeyFormatting(char * s, int k){
  char   *ReturnStr;
  int    Chars;
  int    Count;
  int    Offset;
  char   *Str;

  Str = s;
  Chars = 0;
  while (*Str != 0) {
    if (*Str != '-') {
      Chars++;
    }
    Str++;
  }

  Count = Chars % k == 0 ? k : Chars % k;
  ReturnStr = malloc (Chars + Chars / k + 2);
  Offset = 0;
  Str = s;
  while (*Str != 0) {
    if (*Str != '-') {
      if (*Str >= 'a' && *Str <= 'z') {
        ReturnStr[Offset] = *Str - 0x020;
      } else {
        ReturnStr[Offset] = *Str;
      }
      Offset++;
      Count--;
      if (Count == 0) {
        Count = k;
        ReturnStr[Offset++] = '-';
      }
    }
    Str++;
  }
  if (Offset == 0) {
    ReturnStr[0] = 0;
    return  ReturnStr;
  }
  ReturnStr[Offset - 1] = 0;
  return ReturnStr;
}
#endif
//
// Example 1:
//
// Input: s = "5F3Z-2e-9-w", k = 4
// Output: "5F3Z-2E9W"
// Explanation: The string s has been split into two parts, each part has 4 characters.
// Note that the two extra dashes are not needed and can be removed.
// Example 2:
//
// Input: s = "2-5g-3-J", k = 2
// Output: "2-5G-3J"
// Explanation: The string s has been split into three parts, each part has 2 characters except the first part as it could be shorter as mentioned above.
//
void
main (
  void
  )
{
  printf ("The licenseKeyFormatting is %s\n", licenseKeyFormatting ("5F3Z-2e-9-w", 4));
  printf ("The licenseKeyFormatting is %s\n", licenseKeyFormatting ("2-5g-3-J", 2));
  printf ("The licenseKeyFormatting is %s\n", licenseKeyFormatting ("z---5F3Z-2e-9-w", 4));
  printf ("The licenseKeyFormatting is %s\n", licenseKeyFormatting ("---", 4));
}




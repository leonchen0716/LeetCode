#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int strStr(char * haystack, char * needle){

  int Index;
  int StrLength;
  int NeedleLength;

  if (needle == NULL || needle[0] == 0) {
    return 0;
  }
  StrLength    = strlen (haystack);
  NeedleLength = strlen (needle);

  for (Index = 0; Index < StrLength - NeedleLength + 1; Index++) {
    if (memcmp (haystack + Index, needle, NeedleLength) == 0) {
      return Index;
    }
  }
  return -1;

}

main (
  void
  )
{
  char *Str = "abcadfsa";
  char *Str2 = "hello";
  char *Str3 = "aaaaa";
  char *Str4 = "";

  printf ("The Str  value is %d\n", strStr (Str, "bc"));
  printf ("The Str2 value is %d\n", strStr (Str2, "ll"));
  printf ("The Str3 value is %d\n", strStr (Str3, "bba"));
  printf ("The Str4 value is %d\n", strStr (Str4, ""));

}
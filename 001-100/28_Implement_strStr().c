#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int MyCmp (char *Data1, char *Data2, int Len) {
 int Index;

 for (Index = 0; Index < Len; Index++) {
   if (Data1[Index] != Data2[Index]) {
     return -1;
   }
 }
 return 0;

}
//
//
// 79 / 79 test cases passed.
// Status: Accepted
// Runtime: 4 ms
// Memory Usage: 5.9 MB
//
int strStr(char * haystack, char * needle){

  int Index;
  int StrLength;
  int NeedleLength;

  if (needle == NULL || needle[0] == 0) {
    return 0;
  }
  StrLength    = strlen (haystack);
  NeedleLength = strlen (needle);
  //
  // Performance is better if implementing compare function by ourselves.
  // 12 ms vs 4 ms
  //
  for (Index = 0; Index < StrLength - NeedleLength + 1; Index++) {
//    if (memcmp (haystack + Index, needle, NeedleLength) == 0) {
    if (MyCmp (haystack + Index, needle, NeedleLength) == 0) {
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
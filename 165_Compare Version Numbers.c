#include <stdio.h>
#include <stdbool.h>

//
// Convert string to int version and move the str to next version.
// If already reaching to end of string, return 0 and still point to end of string.
//
int GetVersion (char **Str) {

  char   *Cur;
  int    Version;

  Cur = *Str;
  Version = 0;
  while (*Cur != '.' && *Cur != 0) {
    Version *= 10;
    Version += (*Cur - '0');
    Cur++;
  }
  if (*Cur == '.') {
    Cur++;
  }
  *Str = Cur;

  return Version;
}
//
// Given two version numbers, version1 and version2, compare them.
//
// Version numbers consist of one or more revisions joined by a dot '.'. Each revision consists
// of digits and may contain leading zeros. Every revision contains at least one character. Revisions are
// 0-indexed from left to right, with the leftmost revision being revision 0, the next revision being
// revision 1, and so on. For example 2.5.33 and 0.1 are valid version numbers.
//
// To compare version numbers, compare their revisions in left-to-right order. Revisions are compared using
// their integer value ignoring any leading zeros. This means that revisions 1 and 001 are considered equal.
// If a version number does not specify a revision at an index, then treat the revision as 0. For example,
// version 1.0 is less than version 1.1 because their revision 0s are the same, but their revision 1s are 0
// and 1 respectively, and 0 < 1.
//
// Return the following:
//
// If version1 < version2, return -1.
// If version1 > version2, return 1.
// Otherwise, return 0.
//
//
// Input: version1 = "1.01", version2 = "1.001"
// Output: 0
//
// Input: version1 = "1.0", version2 = "1.0.0"
// Output: 0
//
// Input: version1 = "0.1", version2 = "1.1"
// Output: -1
//
// Input: version1 = "1.0.1", version2 = "1"
// Output: 1
//
// Input: version1 = "7.5.2.4", version2 = "7.5.3"
// Output: -1
//
// Runtime: 0 ms
//
int compareVersion(char * version1, char * version2){

  int Ver1;
  int Ver2;

  //
  // implement function to get version and compare version.
  //
  while (*version1 != 0 || *version2 != 0) {
    Ver1 = GetVersion (&version1);
    Ver2 = GetVersion (&version2);
    if (Ver1 > Ver2) {
      return 1;
    }
    if (Ver1 < Ver2) {
      return -1;
    }
  }
  return 0;
}

void
main (
  void
  )
{
  printf ("Two version is same ? %d\n", compareVersion ("1.01", "1.001"));
  printf ("Two version is same ? %d\n", compareVersion ("1.0", "1.0.0"));
  printf ("Two version is same ? %d\n", compareVersion ("0.1", "1.1"));
  printf ("Two version is same ? %d\n", compareVersion ("1.0.1", "1"));
  printf ("Two version is same ? %d\n", compareVersion ("7.5.2.4", "7.5.3"));
  printf ("Two version is same ? %d\n", compareVersion ("1", "1.1"));
}

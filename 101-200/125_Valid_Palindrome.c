#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

bool IsValidChar (char C) {

  if ((C >= '0' && C <= '9') || (C >= 'A' && C <= 'Z') || (C >= 'a' && C <= 'z')) {
    return true;
  }
  return false;
}

char UpperCase (char C) {
  if (C >= 'a' && C <= 'z') {
    return C - 0x20;
  }
  return C;
}
#if 0
//
// Given a string s, determine if it is a palindrome, considering only
// alphanumeric characters and ignoring cases.
//
//
// Input: s = "A man, a plan, a canal: Panama"
// Output: true
// Explanation: "amanaplanacanalpanama" is a palindrome.
//
// Input: s = "race a car"
// Output: false
// Explanation: "raceacar" is not a palindrome.
//
bool isPalindrome(char * s){
  int Len;
  int Start;
  int End;

  if (s == NULL) {
    return 0;
  }
  Len = strlen (s);
  //
  // Try to add some code to handle all of the characters in invalid characters case. I assume it should
  // be failed case. However, this test case considers it is passed case. If so, I can rewrite the code to
  // make it more concise. But it is pretty easy so I keep the original code here.
  //
  for (Start = 0; !IsValidChar (s[Start]) && s[Start] != 0; Start++);
  if (s[Start] == 0) {
    return true;
  }
  for (End = Len - 1; !IsValidChar (s[End]); End--);
  if (Start == End) {

    return true;
  }
  if (UpperCase (s[Start]) != UpperCase (s[End])) {
    return false;
  }

  while (true) {
    Start++;
    while (!IsValidChar (s[Start])) {
      Start++;
    }
    End--;
    while (!IsValidChar (s[End])) {
      End--;
    }
    if (Start > End) {
      break;
    }
    if (UpperCase (s[Start]) != UpperCase (s[End])) {
      return false;
    }
  }
  return true;
}
#endif
//
// Runtime 2 ms
// Beats 64.94% of users with C
// Memory 6.31 MB
// Beats 36.93% of users with C
//
bool isPalindrome(char * s){
  int Start;
  int End;
  int Index;

  if (s == NULL) {
    return 0;
  }
  //
  // Remove invalid character first.
  //
  End = 0;
  for (Index = 0; s[Index] != 0; Index++) {
    if (IsValidChar (s[Index])) {
      s[End++] = UpperCase (s[Index]);
    }
  }
  //
  // Check the udpated string is whether a Palindrome
  //
  Start = 0;
  End--;
  for (Start = 0; End > Start; End--, Start++) {
    if (s[Start] != s[End]) {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  printf ("The string is palindrome ? %s\n", isPalindrome("A man, a plan, a canal: Panama") ? "True" : "False");
  printf ("The string is palindrome ? %s\n", isPalindrome("race a car") ? "True" : "False");
  printf ("The string is palindrome ? %s\n", isPalindrome(" ") ? "True" : "False");
}

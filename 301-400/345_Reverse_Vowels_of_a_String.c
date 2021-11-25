#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintSting (char *Str, int Size) {
  int  Index;

  printf ("\n");
  for (Index = 0; Index < Size; Index++) {
    printf ("%c", Str[Index]);
  }
  printf ("\n");
}

#define SWAP(x,y) {char t; t = x; x = y; y = t;}

bool IsVowels (char c) {

 if (c == 'a' || c == 'A' || c == 'e' || c == 'E' || c == 'i' || c == 'I' ||
     c == 'o' || c == 'O' || c == 'u' || c == 'U') {
   return true;
 }
 return false;

}

//
// Given a string s, reverse only all the vowels in the string and return it.
//
// The vowels are 'a', 'e', 'i', 'o', and 'u', and they can appear in both cases.
//
// Runtime: 0 ms
// Memory Usage: 6.7 MB
 //
char * reverseVowels(char * s){
  int  Left;
  int  Right;
  int  Len;

  Len = strlen (s);

  Left = 0;
  Right = Len - 1;
  while (true) {
    while (true) {
      if (Left >= Right) {
        return s;
      }
      if (IsVowels (s[Left])) {
        break;
      }
      Left++;
    }
    while (true) {
      if (Left >= Right) {
        return s;
      }
      if (IsVowels (s[Right])) {
        break;
      }
      Right--;
    }
    SWAP (s[Left], s[Right]);
    Left++;
    Right--;
  }
  return s;
}

void
main (
  void
  )
{

//
//  Example 1:
//
//  Input: s = "hello"
//  Output: "holle"
//  Example 2:
//
//  Input: s = "leetcode"
//  Output: "leotcede"
//

  char Str1[6] = {'h','e','l','l','o', 0};
  char Str2[9] = {'l','e','e','t','c','o','d','e', 0};
  char *Str;

  printf ("%s\n", Str1);
  Str = reverseVowels (Str1);
  printf ("%s\n", Str);
  printf ("%s\n", Str2);
  Str = reverseVowels (Str2);
  printf ("%s\n", Str);
}




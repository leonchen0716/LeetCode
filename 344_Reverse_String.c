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

//
// Write a function that reverses a string. The input string is given as
// an array of characters s.
//
// Runtime: 48 ms
// Memory Usage: 12.5 MB
//
void reverseString(char* s, int sSize){
  int  Left;
  int  Right;

  Left = 0;
  Right = sSize - 1;
  while (Left < Right) {
   SWAP (s[Left], s[Right]);
   Left++;
   Right--;
  }
}

void
main (
  void
  )
{
  //
  // Example 1:
  //
  // Input: s = ["h","e","l","l","o"]
  // Output: ["o","l","l","e","h"]
  // Example 2:
  //
  // Input: s = ["H","a","n","n","a","h"]
  // Output: ["h","a","n","n","a","H"]
  //
  char Str1[5] = {'h','e','l','l','o'};
  char Str2[6] = {'H','a','n','n','a','h'};

  PrintSting (Str1, 5);
  reverseString (Str1, 5);
  PrintSting (Str1, 5);
  PrintSting (Str2, 6);
  reverseString (Str2, 6);
  PrintSting (Str2, 6);
}




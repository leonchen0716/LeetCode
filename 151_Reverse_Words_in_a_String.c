#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;
//
// Given an input string s, reverse the order of the words.
//
// A word is defined as a sequence of non-space characters. The words in
// s will be separated by at least one space.
//
// Return a string of the words in reverse order concatenated by a single space.
//
// Note that s may contain leading or trailing spaces or multiple spaces between two words.
// The returned string should only have a single space separating the words. Do not include
// any extra spaces.
//
//
// Input: s = "the sky is blue"
// Output: "blue is sky the"
//
// Input: s = "  hello world  "
// Output: "world hello"
// Explanation: Your reversed string should not contain leading or trailing spaces.
//
// Input: s = "a good   example"
// Output: "example good a"
// Explanation: You need to reduce multiple spaces between two words to a single space in the reversed string.
//
// Input: s = "  Bob    Loves  Alice   "
// Output: "Alice Loves Bob"
//
// Input: s = "Alice does not even like bob"
// Output: "bob like even not does Alice"
//
char * reverseWords(char * s){
  int Len;
  int Right;
  int Left;
  int Total;
  int Index;

  Len = strlen (s);
//  printf ("The string len is %d\n", Len);

  //
  // remove leading space, multiple space between words and trailing space.
  //
  for (Index = 0; Index < Len && s[Index] == ' '; Index++);
  if (Index == Len) {
    return NULL;
  }
  Total = 0;
  Right = Index;
  while (Right < Len) {
    for (; Right < Len && s[Right] != ' '; Right++) {
      s[Total++] = s[Right];
    }
    if (Right >= Len) {
      break;
    }
    for (;Right < Len && s[Right] == ' '; Right++);
    s[Total++] = ' ';
  }

  if (s[Total - 1] == ' ') {
    s[Total - 1] = 0;
  } else {
    s[Total] = 0;
  }
  Len = strlen (s);
  printf ("string is \"%s\" and the string len is %d\n", s, strlen (s));
  //
  // Reverse string....
  //
  Left = 0;
  Right = Len - 1;
  while (Left < Right) {
    SWAP (s[Left], s[Right]);
    Left++;
    Right--;
  }
  printf ("string is \"%s\" and the string len is %d\n", s, strlen (s));
  //
  // Reverse Word....
  //
  Index = 0;
  while (Index < Len) {
    Left = Index;
    for (Right = Index; Right < Len && s[Right] != ' '; Right++);
    Index = Right + 1;
    Right--;
    while (Left < Right) {
      SWAP (s[Left], s[Right]);
      Left++;
      Right--;
    }
  }
  printf ("string is \"%s\" and the string len is %d\n", s, strlen (s));
  return NULL;

}


int
main (
  void
)
{
  reverseWords ("the sky is blue");
  reverseWords ("  hello world  ");
  reverseWords ("a good   example");
  reverseWords ("  Bob    Loves  Alice   ");
  reverseWords ("Alice does not even like bob");
}
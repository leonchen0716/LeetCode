#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;

void Reverse (char *Str, int Len) {
  int  Start;
  int  End;

  Start = 0;
  End = Len - 1;
  while (Start < End) {
    SWAP (Str[Start], Str[End]);
    Start++;
    End--;
  }
}

//
// Given a string s, reverse the order of characters in each word within a sentence
// while still preserving whitespace and initial word order.
//
// Runtime: 8 ms
// Memory Usage: 7 MB
//
char * reverseWords(char * s){
  int Start;
  int End;

  End = 0;
  while (s[End] == ' ') {
    End++;
  }
  Start = End;
  while (s[End] != 0) {
    if (s[End] == ' ') {
      Reverse (&s[Start], End - Start);
      while (s[End] == ' ') {
        End++;
      }
      if (s[End] == 0) {
        return s;
      }
      Start = End;
    }
    End++;
  }
  Reverse (&s[Start], End - Start);
  return s;
}
//
// Example 1:
//
// Input: s = "Let's take LeetCode contest"
// Output: "s'teL ekat edoCteeL tsetnoc"
// Example 2:
//
// Input: s = "God Ding"
// Output: "doG gniD"
//
void
main (
  void
  )
{
  printf ("reverseWords is \"%s\"\n", reverseWords ("Let's take LeetCode contest"));
  printf ("reverseWords is \"%s\"\n", reverseWords ("God Ding"));
  printf ("reverseWords is \"%s\"\n", reverseWords ("Let's take LeetCode contest   "));
  printf ("reverseWords is \"%s\"\n", reverseWords ("God    Ding"));
}
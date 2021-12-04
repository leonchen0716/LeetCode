#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// You are given a string s, return the number of segments in the string.
//
// A segment is defined to be a contiguous sequence of non-space characters.
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
//
int countSegments(char * s){
  int Count;
  bool PreSpace;

  PreSpace = true;
  Count = 0;
  while (*s != 0) {
    if (*s != ' ') {
      if (PreSpace) {
        Count++;
        PreSpace = false;
      }
    } else {
      PreSpace = true;
    }
    s++;
  }
  return Count;
}
//
// Example 1:
//
// Input: s = "Hello, my name is John"
// Output: 5
// Explanation: The five segments are ["Hello,", "my", "name", "is", "John"]
// Example 2:
//
// Input: s = "Hello"
// Output: 1
// Example 3:
//
// Input: s = "love live! mu'sic forever"
// Output: 4
// Example 4:
//
// Input: s = ""
// Output: 0
//
void
main (
  void
  )
{
  printf ("countSegments is %d\n", countSegments ("Hello, my name is John"));
  printf ("countSegments is %d\n", countSegments ("Hello"));
  printf ("countSegments is %d\n", countSegments ("love live! mu'sic forever"));
  printf ("countSegments is %d\n", countSegments (""));
}




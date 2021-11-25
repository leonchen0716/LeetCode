#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define   NOT_FOUND   -1
#define   MUL_FOUND   -2

//
//Given a string s, find the first non-repeating character in it
//and return its index. If it does not exist, return -1.
//
// Runtime: 8 ms
// Memory Usage: 7.2 M
//
int firstUniqChar(char * s){
  int  Record[128];
  int  Index;
  int  Min;

  //
  // using bucket sort to improve performance.
  //
  for (Index = 'a'; Index <= 'z'; Index++) {
    Record[Index] = NOT_FOUND;
  }
  for (Index = 0; s[Index] != 0; Index++) {
    if (Record[s[Index]] == NOT_FOUND) {
      Record[s[Index]] = Index;
    } else if (Record[s[Index]] != MUL_FOUND) {
      Record[s[Index]] = MUL_FOUND;
    }
  }
  Min = -1;
  for (Index = 'a'; Index <= 'z'; Index++) {
    if (Record[Index] == NOT_FOUND || Record[Index] == MUL_FOUND) {
      continue;
    }
    if (Min == -1 ||  Min > Record[Index]) {
      Min = Record[Index];
    }
  }
  return Min;
}

//
// Example 1:
//
// Input: s = "leetcode"
// Output: 0
// Example 2:
//
// Input: s = "loveleetcode"
// Output: 2
// Example 3:
//
// Input: s = "aabb"
// Output: -1
//
void
main (
  void
  )
{

  printf ("firstUniqChar %d\n", firstUniqChar ("leetcode"));

  printf ("firstUniqChar %d\n", firstUniqChar ("loveleetcode"));

  printf ("firstUniqChar %d\n", firstUniqChar ("aabb"));

}




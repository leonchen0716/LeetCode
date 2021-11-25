#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  int Value;
  int LeftSquare;
} STR_NODE;

//
// Given an encoded string, return its decoded string.
//
// The encoding rule is: k[encoded_string], where the encoded_string inside the square brackets is
//   being repeated exactly k times. Note that k is guaranteed to be a positive integer.
//
// You may assume that the input string is always valid; No extra white spaces, square brackets are
// well-formed, etc.
//
// Furthermore, you may assume that the original data does not contain any digits and that digits are
// only for those repeat numbers, k. For example, there won't be input like 3a or 2[4].
//
// Runtime: 0 ms
// Memory Usage: 6.3 MB
//
char * decodeString(char * s){
  STR_NODE   Node[15];
  int        UsedNode;
  int        Index;
  int        Index2;
  int        Length;
  int        RightSquare;
  int        LeftSquare;
  int        Value;
  char       *Buffer;

  //
  // As the above example, we need use recursion soluttion to resolve this problem.
  // This is because we need handle multiple layer sqaure braces.
  // But, we still can use stack to store the value and right square to resolve this problem.
  // Fianlly, using stack to implement soluton.

  Value      = 0;
  UsedNode   = 0;
  Length     = 0;
  Buffer = (char *)malloc (300 * 30);
  for (Index = 0; s[Index] != 0; Index++) {
    if (s[Index] >= '0' && s[Index] <= '9') {
      Value = Value * 10 + s[Index] - '0';
    } else if (s[Index] == '[') {
      Node[UsedNode].Value      = Value;
      Node[UsedNode].LeftSquare = Length;
      UsedNode++;
      Value = 0;
    } else if (s[Index] == ']') {
      UsedNode--;
      LeftSquare  = Node[UsedNode].LeftSquare;
      Value       = Node[UsedNode].Value;
      RightSquare = Length;
      while (Value != 1) {
        for (Index2 = LeftSquare; Index2 < RightSquare; Index2++) {
          Buffer[Length++] = Buffer[Index2];
        }
        Value--;
      }
      Value  = 0;
    } else {
      Buffer[Length++] = s[Index];
    }
  }
  Buffer[Length] = 0;
  return Buffer;
}
//
// Example 1:
//
// Input: s = "3[a]2[bc]"
// Output: "aaabcbc"
// Example 2:
//
// Input: s = "3[a2[c]]"
// Output: "accaccacc"
// Example 3:
//
// Input: s = "2[abc]3[cd]ef"
// Output: "abcabccdcdcdef"
// Example 4:
//
// Input: s = "abc3[cd]xyz"
//
// Output: "abccdcdcdxyz"
//
void
main (
  void
  )
{

  printf ("The decode string is \"%s\"\n", decodeString ("3[a]2[bc]"));
  printf ("The decode string is \"%s\"\n", decodeString ("3[a2[c]]"));
  printf ("The decode string is \"%s\"\n", decodeString ("2[abc]3[cd]ef"));
  printf ("The decode string is \"%s\"\n", decodeString ("abc3[cd]xyz"));

}




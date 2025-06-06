#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

#if 0
//
// You are given a string s and a robot that currently holds an empty string t.
// Apply one of the following operations until s and t are both empty:
//
// Remove the first character of a string s and give it to the robot. The robot will
// append this character to the string t.
// Remove the last character of a string t and give it to the robot. The robot will
// write this character on paper.
// Return the lexicographically smallest string that can be written on the paper.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists of only English lowercase letters.
//
// Runtime  23 ms    Beats  20.00%
// Memory   17.63 MB Beats  50.00%
//
char* robotWithString(char* s) {
  int  Record[26] = {0};
  int  Index;
  int  Len;
  char *Result;
  char *Stack;
  int  Rare;
  int  Offset;
  int  StrOffset;

  Len = strlen (s);
  //
  // Record the count of every character.
  //
  for (Index = 0; Index < Len; Index++) {
    Record[s[Index] - 'a']++;
  }
  Result = calloc (Len + 1, sizeof(char));
  Stack  = malloc ((Len + 1) * sizeof(char));

  //
  // Build result string from small character to large character.
  //
  Rare      = 0;
  Offset    = 0;
  StrOffset = 0;
  for (Index = 0; Index < 26; Index++) {
    while (Record[Index] != 0 && Offset < Len) {
      //
      // If the data in stack is equal or smaller than current character.
      // move the data in result string directly.
      //
      if (Rare > 0 && Stack[Rare - 1] <= Index + 'a') {
        Result[StrOffset++] = Stack[--Rare];
        continue;
      }
      //
      // If the character in string and current character are the same.
      // move it to result string directly.
      //
      if (s[Offset] == Index + 'a') {
        Record[Index]--;
        Result[StrOffset++] = s[Offset++];
        continue;
      }
      //
      // move the caracter to Stack and sub the character count in record.
      //
      Record[s[Offset] - 'a']--;
      Stack[Rare++] = s[Offset++];
    }
  }
  //
  // After checking all of the current character, may have some string in input string.
  // parsing remaining string.
  //
  while (Offset < Len) {
    if (Rare > 0 && Stack[Rare - 1] <= s[Offset]) {
      Result[StrOffset++] = Stack[--Rare];
    } else {
      Stack[Rare++] = s[Offset++];
    }
  }
  //
  // put all of the data from stack to result string.
  //
  while (Rare > 0) {
    Result[StrOffset++] = Stack[--Rare];
  }
  free (Stack);
  return Result;
}
#endif

int GetSmall (int *Record, int Cur) {
  int  Index;

  if (Cur >= 25) {
    return 25;
  }
  if (Record[Cur] != 0) {
    return Cur;
  }
  for (Index = Cur + 1; Index < 26; Index++) {
    if (Record[Index] != 0) {
      return Index;
    }
  }
  return 25;
}

//
// You are given a string s and a robot that currently holds an empty string t.
// Apply one of the following operations until s and t are both empty:
//
// Remove the first character of a string s and give it to the robot. The robot will
// append this character to the string t.
// Remove the last character of a string t and give it to the robot. The robot will
// write this character on paper.
// Return the lexicographically smallest string that can be written on the paper.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists of only English lowercase letters.
//
// Runtime  22 ms    Beats  20.00%
// Memory   17.64 MB Beats  50.00%
//
char* robotWithString(char* s) {
  int  Record[26] = {0};
  int  Index;
  int  Len;
  char *Result;
  char *Stack;
  int  Rare;
  int  Offset;
  int  MostSmall;

  Len = strlen (s);
  //
  // Record the count of every character.
  //
  for (Index = 0; Index < Len; Index++) {
    Record[s[Index] - 'a']++;
  }

  Result = calloc (Len + 1, sizeof(char));
  Stack  = malloc ((Len + 1) * sizeof(char));

  //
  // Build result string from small character to large character.
  //
  Rare      = 0;
  Offset    = 0;
  MostSmall = 0;

  for (Index = 0; Index < Len; Index++) {
    Stack[Rare++] = s[Index];
    Record[s[Index] - 'a']--;
    MostSmall = GetSmall (Record, MostSmall);
    while (Rare > 0 && MostSmall + 'a' >= Stack[Rare - 1]) {
      Result[Offset++] = Stack[--Rare];
    }
  }
  while (Rare > 0) {
    Result[Offset++] = Stack[--Rare];
  }

  free (Stack);
  return Result;
}

int
main (
  void
  )
{
  char  *Str;
  //
  // Example 1:
  //
  // Input: s = "zza"
  // Output: "azz"
  // Explanation: Let p denote the written string.
  // Initially p="", s="zza", t="".
  // Perform first operation three times p="", s="", t="zza".
  // Perform second operation three times p="azz", s="", t="".
  // Example 2:
  //
  // Input: s = "bac"
  // Output: "abc"
  // Explanation: Let p denote the written string.
  // Perform first operation twice p="", s="c", t="ba".
  // Perform second operation twice p="ab", s="c", t="".
  // Perform first operation p="ab", s="", t="c".
  // Perform second operation p="abc", s="", t="".
  // Example 3:
  //
  // Input: s = "bdda"
  // Output: "addb"
  // Explanation: Let p denote the written string.
  // Initially p="", s="bdda", t="".
  // Perform first operation four times p="", s="", t="bdda".
  // Perform second operation four times p="addb", s="", t="".
  //

  printf ("\n\n");

  Str = robotWithString ("zza");
  if (strcmp ("azz", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "azz", Str);
  }

  Str = robotWithString ("bac");
  if (strcmp ("abc", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "abc", Str);
  }
  Str = robotWithString ("bdda");
  if (strcmp ("addb", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "addb", Str);
  }

  Str = robotWithString ("vzhofnpo");
  if (strcmp ("fnohopzv", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "fnohopzv", Str);
  }

  return 0;
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

//
// Given a string s, remove duplicate letters so that every letter appears once and
// only once. You must make sure your result is the smallest in lexicographical order
// among all possible results.
//
// Input: s = "bcabc"
// Output: "abc"
//
// Input: s = "cbacdcbc"
// Output: "acdb"
//
// Runtime: 4 ms
// Memory Usage: 5.8 MB
//
char * removeDuplicateLetters(char * s){
  char  *Result;
  int   Count[26] = {0};
  char  Visited[26] = {0};
  int   Index;
  int   Top;

  //
  // Calculate every character appears count first.
  //
  for (Index = 0; s[Index] != 0; Index++) {
    Count[s[Index] - 'a']++;
  }
  Result = (char *)malloc (27);
  Top = 0;
  for (Index = 0; s[Index] != 0; Index++) {
    Count[s[Index] - 'a']--;
    if (Visited[s[Index] - 'a']) {
      continue;
    }
    //
    // Once new character appears, evaluate is it possible to
    // small the lexicographical order throgh remove existing
    // characters
    //
    while (Top != 0 && s[Index] < Result[Top - 1] &&
           Count[Result[Top - 1] - 'a'] != 0) {
      Visited[Result[Top - 1] - 'a'] = false;
      Top--;
    }

    Result[Top++] = s[Index];
    Visited[s[Index] - 'a'] = true;
  }
  Result[Top] = 0;

  return Result;
}


int
main (
  void
  )
{

  printf ("The Result is \"%s\"\n", removeDuplicateLetters ("bcabc"));
  printf ("The Result is \"%s\"\n", removeDuplicateLetters ("cbacdcbc"));
}




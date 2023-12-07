#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



int lengthOfLastWord(char * s){
//  int Len;
//  int EndofWord;
//  int Index;
//
//  Len = strlen (s);
//
//  for (Index = Len - 1; Index >= 0; Index--) {
//    if (isspace (s[Index])) {
//      continue;
//    }
//    EndofWord = Index;
//    for (Index = EndofWord - 1; Index >= 0; Index--) {
//      if (isspace (s[Index])) {
//        break;
//      }
//    }
//    return EndofWord - Index;
//  }
//
//  return 0;

  int Len;
  int Result;
  int Index;

  //
  // 1. From last character to start.
  // 2. skip the space from last character.
  // 3. Calculate the length of last word.
  //
  Len = strlen (s);
  for (Index = Len - 1; Index >= 0 && s[Index] == ' ' ; Index--);

  for (Result = 0; Index >= 0 && s[Index] != ' '; Index--) {
    Result++;
  }
  return Result;
}


main (
  void
  )
{

  printf ("%d\n", lengthOfLastWord ("Hello World"));
  printf ("%d\n", lengthOfLastWord ("Hello"));
  printf ("%d\n", lengthOfLastWord ("   fly me   to   the moon  "));
  printf ("%d\n", lengthOfLastWord ("luffy is still joyboy"));

}
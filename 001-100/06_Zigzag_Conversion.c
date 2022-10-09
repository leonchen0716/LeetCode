#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
char * convert(char * s, int numRows){
  char  *NewStr;
  int   Length;
  int   Index;
  int   Index2;
  int   Factor;
  int   CurrentIndex;


  if (numRows == 1) {
    return s;
  }
  Length = strlen (s);
  NewStr = (char *)malloc (Length + 1);
  Factor = (numRows - 1) * 2;
  CurrentIndex = 0;
  for (Index = 0; Index < Length; Index = Index + Factor) {
    NewStr[CurrentIndex++] = s[Index];
//    printf ("1.Index %d  Index2 %d  %c  \n", CurrentIndex - 1, Index,  s[Index]);
  }
  for (Index2 = 1; Index2 < numRows - 1; Index2++) {
    for (Index = 0; Index - Index2  < Length; Index = Index + Factor) {
      if (Index == 0) {
        if (Index2 + Index < Length) {
          NewStr[CurrentIndex++] = s[Index2 + Index];
//          printf ("2.Index %d  Index2 %d %c  \n", CurrentIndex - 1, Index2 + Index, s[Index2 + Index]);
        }
      } else {
        NewStr[CurrentIndex++] = s[Index - Index2];
//        printf ("3.Index %d  Index2 %d %c  \n", CurrentIndex - 1, Index - Index2, s[Index - Index2]);
        if (Index + Index2 < Length) {
          NewStr[CurrentIndex++] = s[Index + Index2];
//          printf ("4.Index %d  Index2 %d  %c  \n", CurrentIndex - 1, Index + Index2, s[Index + Index2]);
        }
      }
    }
  }
  for (Index = numRows - 1; Index < Length; Index = Index + Factor) {
    NewStr[CurrentIndex++] = s[Index];
//    printf ("5.Index %d  Index2  %c  \n", CurrentIndex - 1, Index, s[Index]);
  }
  NewStr[CurrentIndex] = 0;
  return NewStr;
}
#endif

#if 1
//
// Runtime: 10 ms
// Memory Usage: 36.5 MB
//
char * convert(char * s, int numRows){
  char  *NewStr;
  int   Length;
  int   *Lens;
  char  **StrArray;
  int   Index;
  int   NewStrIndex;
  bool  Increase;
  int   Rows;


  if (numRows == 1) {
    return s;
  }
  //
  // 1. Using extra memory to store characters in every rows
  // 2. Restore to new string form lower row to high row.
  // Result:
  // code is more readable. Time compexity is OK but use much more memory
  //

  //
  // Allocate resource for the usage later.
  //
  Length = strlen (s);
  NewStr = (char *)malloc (Length + 1);
  Lens = (int *)calloc (numRows, sizeof (int));
  StrArray = (char **)malloc (numRows * sizeof (char *));
  for (Index = 0; Index < numRows; Index++) {
    StrArray[Index] = (char *)malloc (Length* sizeof (char));
  }
  //
  // put every character to different strings in string array
  //
  Increase = true;
  Rows     = 0;
  for (Index = 0; Index < Length; Index++) {
    StrArray[Rows][Lens[Rows]] = s[Index];
    Lens[Rows]++;
    if (Increase) {
      Rows++;
      if (Rows == numRows) {
        Rows = numRows - 2;
        Increase = false;
      }
    } else {
      Rows--;
      if (Rows < 0) {
        Rows = 1;
        Increase = true;
      }
    }
  }
  //
  // move characers from string array to new string.
  //
  NewStrIndex = 0;
  for (Rows = 0; Rows < numRows; Rows++) {
    for (Index = 0; Index < Lens[Rows]; Index++) {
      NewStr[NewStrIndex++] = StrArray[Rows][Index];
    }
  }
  NewStr[NewStrIndex] = 0;
  return NewStr;
}
#endif


int
main (
  void
  )
{

  char *s1 = "PAYPALISHIRING";
  char *s2 = "A";
  char *s3 = "Apalindromeisaword,phrase,number,orothersequenceofunitsthatcanbereadthesamewayineitherdirection,withgeneralallowancesforadjustmentstopunctuationandworddividers.";

//  char *s2 = "cbbd";
//  char *s3 = "a";
//  char *s4 = "ac";


  printf ("\nThe sring \"%s\"\n", convert (s1, 3));
  printf ("\nThe sring \"%s\"\n", convert (s2, 3));
  printf ("\nThe sring \"%s\"\n", convert (s3, 2));
//  printf ("The sring \"%s\"\n", longestPalindrome (s2));
//  printf ("The sring \"%s\"\n", longestPalindrome (s3));
//  printf ("The sring \"%s\"\n", longestPalindrome (s4));
  return 0;
}
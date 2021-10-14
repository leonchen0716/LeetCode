#include <stdio.h>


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
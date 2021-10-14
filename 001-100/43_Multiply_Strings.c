#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


void Swap (char *Char1, char *Char2) {

  char Temp;

  Temp   = *Char1;
  *Char1 = *Char2;
  *Char2 = Temp;
}


char * multiply(char * num1, char * num2){
  int  Len1;
  int  Len2;
  int  Index1;
  int  Index2;
  int  Index;
//  int  IndexTen;
  int  TotalLen;
  char *TotalStr;
  int  Value;
  int  Digits;
  int  Tens;
  int  Right;
  int  Left;

  Len1 = strlen (num1);
  Len2 = strlen (num2);
  TotalLen = Len1 + Len2 + 1;
  TotalStr = (char *)malloc (TotalLen);
  TotalStr[0] = 0;
  memset (TotalStr + 1, '0', TotalLen - 1);

  //
  // Handle the special case if any of the number is "0".
  //
  if (num1[0] == '0' || num2[0] == '0') {
    TotalStr[0] = '0';
    TotalStr[1] = 0;
    return TotalStr;
  }

  //
  // Calculate the result and put the string as rever string.
  // ex: 12 * 12 = 144. The array will be [0, '4', '4', '1'].
  //
  for (Index1 = Len1 - 1; Index1 >= 0; Index1--) {
    for (Index2 = Len2 - 1; Index2 >= 0; Index2--) {
      Index = TotalLen - Index1 - Index2 - 2;
      Value = (num1[Index1] - '0') * (num2[Index2] - '0') + (TotalStr[Index] - '0');
      Digits = Value % 10;
      Tens   = Value / 10;
      TotalStr[Index] = (char)(Digits + '0');
      TotalStr[Index + 1] += Tens;
      //
      // This is nunecessary because the carry with be updated naturally.
      //
//      for (IndexTen = 1; TotalStr[Index + IndexTen] > '9'; IndexTen++) {
//        TotalStr[Index + IndexTen] = TotalStr[Index + IndexTen] + '0' - 0x3A;
//        TotalStr[Index + IndexTen + 1] += 1;
//      }
    }
  }
  //
  // Find the first character is not '0'
  //
  for (Index = TotalLen - 1; TotalStr[Index] == '0'; Index--);

  //
  // Revert the string
  //
  Right = Index;
  Left  = 0;
  while (Right > Left) {
    Swap (&TotalStr[Right], &TotalStr[Left]);
    Left++;
    Right--;
  }
  return TotalStr;
}

void
main (
  void
  )
{
  printf ("The String is %s\n", multiply ("0", "0"));
  printf ("The String is %s\n", multiply ("2", "3"));
  printf ("The String is %s\n", multiply ("123", "456"));
  printf ("The String is %s\n", multiply ("999", "999"));

}
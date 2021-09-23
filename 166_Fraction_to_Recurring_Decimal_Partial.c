#include <stdio.h>
#include <stdbool.h>

int  Record[10000];
char String[10000];

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;


int FindRemainder (int Count) {
  int Index;
  int Remainder;

  if (Count < 2) {
    return -1;
  }
  Remainder = Record[Count - 1];

  for (Index = 0; Index < Count - 1; Index++) {
    if (Record[Index] == Remainder) {
      return Index;
    }
  }
  return -1;
}

void
main (
  void
  )
{
  int   Count;
  int   Divisor;
  int   Divenden;
  int   Result;
  int   Remainder;
  int   Index;
  int   StrCount;
  int   DecimalIndex;
  int   FoundIndex;
  int   CycleCount;
  int   CycleIndex;


  //
  // Convert Fraction to Decimal.
  // If the fractional part is repeating, enclose the repeating part in parentheses.
  // Ex: 2/3 will display 0.(6) and 3/2 will display 1.5.
  //
  // TODO: 1. need handle negative case.
  //       2. need handle the overflow case.
  //       3. Using uthash to find the repeating part.
  //
  Count    = 0;
  Divisor  = 2;
  Divenden = 3;
  Result = Divisor / Divenden;

  StrCount = 0;
  if (Result != 0) {
    while (Result != 0) {
      Remainder = Result % 10;
      String[StrCount++] = (char)(Remainder + '0');
      Result /= 10;
    }
    for (Index = 0; Index < StrCount / 2; Index ++) {
      SWAP (String[Index], String[StrCount - Index]);
    }
  } else {
    String[StrCount++] = '0';
  }

  Remainder = Divisor % Divenden;
  if (Remainder == 0) {
    String[StrCount] = 0;
    return;
  }
  String[StrCount++] = '.';
  DecimalIndex = StrCount;
  FoundIndex = -1;
  while (Count < 10000 && Remainder != 0){
    Record[Count++] = Remainder;
    FoundIndex = FindRemainder (Count);
    if (FoundIndex != -1) {
      break;
    }
    Divisor = Remainder * 10;
    Result = Divisor / Divenden;
    String[StrCount++] = (char)(Result + '0');
    Remainder = Divisor % Divenden;
  }
  if (Remainder != 0) {
    CycleCount = Count - FoundIndex - 1;
    CycleIndex = DecimalIndex + FoundIndex;
    String[StrCount + 1] = ')';
    String[StrCount + 2] = 0;
    for (Index = StrCount - 1; Index >= CycleIndex; Index--) {
      String[Index + 1] = String[Index];
    }
    String[CycleIndex] = '(';
  } else {
    String[StrCount] = 0;
  }
  for (Index = 0; Index < Count; Index++) {
    if (Index % 8 == 0) {
      printf ("\n");
    }
    printf ("%3d   ", Record[Index]);
  }

  printf ("\nThe string is \"%s\"\n", String);


}

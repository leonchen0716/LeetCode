#include <stdio.h>
#include <stdbool.h>
//
// Given a string columnTitle that represents the column title
// as appear in an Excel sheet, return its corresponding column number.
// A -> 1
// B -> 2
// C -> 3
// ...
// Z -> 26
// AA -> 27
// AB -> 28
//
// Input: columnTitle = "AB"
// Output: 28
//
// Input: columnTitle = "ZY"
// Output: 701
//
// Input: columnTitle = "FXSHRXW"
// Output: 2147483647
//
// Runtime: 4 ms
// Memory Usage: 5.6 MB
//
int titleToNumber(char * columnTitle){
  int  Total;

  Total = 0;
  while (*columnTitle != 0) {
    Total *= 26;
    Total += (*columnTitle - 'A' + 1);
    columnTitle++;
  }

  return Total;

}


main (
  void
  )
{

  printf ("Totla numer is %d\n", titleToNumber ("ZY"));
  printf ("Totla numer is %d\n", titleToNumber ("A"));
  printf ("Totla numer is %d\n", titleToNumber ("AB"));
  printf ("Totla numer is %d\n", titleToNumber ("FXSHRXW"));

}



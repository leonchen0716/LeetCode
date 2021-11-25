#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

int GetOns (int Num) {
 int  Count;

 Count = 0;
 while (Num != 0) {
   Num &= Num - 1;
   Count++;
 }
 return Count;

}

//
//A binary watch has 4 LEDs on the top which represent the hours (0-11), and the 6 LEDs on the bottom represent the
//minutes (0-59). Each LED represents a zero or one, with the least significant bit on the right.
//
//For example, the below binary watch reads "4:51".
//
//
//Given an integer turnedOn which represents the number of LEDs that are currently on, return all possible times
//the watch could represent. You may return the answer in any order.
//
//The hour must not contain a leading zero.
//
//For example, "01:00" is not valid. It should be "1:00".
//The minute must be consist of two digits and may contain a leading zero.
//
//For example, "10:2" is not valid. It should be "10:02".
//
// Runtime: 2 ms
// Memory Usage: 5.8 MB
//
char ** readBinaryWatch(int turnedOn, int* returnSize){
  char  **ReturnBuffer;
  int   Size;
  int   Min;
  int   Hour;
  int   TurnOnS[60];

  ReturnBuffer = malloc (720 * sizeof (char *));

  for (Min = 0; Min < 60; Min++) {
    TurnOnS[Min] = GetOns (Min);
  }
  Size = 0;
  for (Hour = 0; Hour < 12; Hour++) {
    for (Min = 0; Min < 60; Min++) {
      if (TurnOnS[Hour] + TurnOnS[Min] == turnedOn) {
        ReturnBuffer[Size] = malloc (6);
        sprintf (ReturnBuffer[Size++], "%d:%02d", Hour, Min);
      }
    }
  }

  *returnSize = Size;
  return ReturnBuffer;
}


//
//Example 1:
//
//Input: turnedOn = 1
//Output: ["0:01","0:02","0:04","0:08","0:16","0:32","1:00","2:00","4:00","8:00"]
//Example 2:
//
//Input: turnedOn = 9
//Output: []
//
void
main (
  void
  )
{
  char    **ReturnBuffer;
  int     Size;

  ReturnBuffer = readBinaryWatch (1, &Size);
  PrintStringArray (ReturnBuffer, Size);
}




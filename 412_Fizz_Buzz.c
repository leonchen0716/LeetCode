#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
//Runtime: 4 ms
//Memory Usage: 6.8 MB
//
char ** fizzBuzz(int n, int* returnSize){
  char *FizzBuzz;
  char *Fizz;
  char *Buzz;
  char *Value;
  char **Return;
  int  Index;

  FizzBuzz = malloc (9);
  Fizz     = malloc (5);
  Buzz     = malloc (5);
  Return   = malloc (n * sizeof (char *));

  sprintf (FizzBuzz, "%s", "FizzBuzz");
  sprintf (Fizz, "%s", "Fizz");
  sprintf (Buzz, "%s", "Buzz");

  for (Index = 0; Index < n; Index++) {
    if ((Index + 1) % 15 == 0) {
      Return[Index] = FizzBuzz;
    } else if ((Index + 1) % 5 == 0) {
      Return[Index] = Buzz;
    } else if ((Index + 1) % 3 == 0) {
      Return[Index] = Fizz;
    } else {
      Value = malloc (6);
      sprintf (Value, "%d", Index + 1);
      Return[Index] = Value;
    }
  }
  *returnSize = n;
  return Return;
}
//
// Example 1:
//
// Input: n = 3
// Output: ["1","2","Fizz"]
// Example 2:
//
// Input: n = 5
// Output: ["1","2","Fizz","4","Buzz"]
// Example 3:
//
// Input: n = 15
// Output: ["1","2","Fizz","4","Buzz","Fizz","7","8","Fizz","Buzz","11","Fizz","13","14","FizzBuzz"]
//
void
main (
  void
  )
{
  int   ReturnSize;
  char  **ReturnBuffer;

  ReturnBuffer = fizzBuzz (3, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = fizzBuzz (5, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = fizzBuzz (15, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);

}
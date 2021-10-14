#include <stdio.h>
#include <stdbool.h>

int
StrToValue (char *Str, int Count) {
  int   Index;
  int   Value;

  Value = 0;
  for (Index = 0; Index < Count; Index++) {
    Value = Value * 10 + (Str[Index] - '0');
  }
  return Value;
}


char*  ValuetoStr (char *Buffer, int Value) {
  char  TempBuffer[4] = {0};

  sprintf (TempBuffer, "%d", Value);
  memcpy (Buffer, TempBuffer, 3);
  while (*Buffer != 0) {
    Buffer++;
  }
  return Buffer;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
// Given a string s containing only digits, return all possible valid IP addresses
// that can be obtained from s. You can return them in any order.
//
// A valid IP address consists of exactly four integers, each integer is between 0 and 255,
// separated by single dots and cannot have leading zeros. For example, "0.1.2.201" and
// "192.168.1.1" are valid IP addresses and "0.011.255.245", "192.168.1.312" and "192.168@1.1"
// are invalid IP addresses.
//
// Input: s = "25525511135"
// Output: ["255.255.11.135","255.255.111.35"]
//
// Input: s = "010010"
// Output: ["0.10.0.10","0.100.1.0"]
//
char ** restoreIpAddresses(char * s, int* returnSize){
  int Len;
  int a, b, c, d;
  int A, B, C, D;
  int BaseSize;
  char **ReturnBuffer;
  char *Buffer;

  Len = strlen (s);
  *returnSize = 0;
  if (Len < 4 || Len > 12) {
    return NULL;
  }

  BaseSize = 0x10;

  ReturnBuffer = (char **)calloc (BaseSize, sizeof (char *));


  for (a = 1; a <= 3; a++) {
    for (b = 1; b <= 3; b++) {
      for (c = 1; c <= 3; c++) {
        for (d = 1; d <= 3; d++) {
          if (a + b + c + d != Len ||
             (s[0] == '0' && a != 1) || (s[a] == '0' && b != 1) ||
             (s[a + b] == '0' && c != 1) || (s[a + b + c] == '0' && d != 1))  {
            continue;
          }
          A = StrToValue (s + 0, a);
          B = StrToValue (s + a, b);
          C = StrToValue (s + a + b, c);
          D = StrToValue (s + a + b + c, d);

          if (A <= 255 && B <= 255 && C <= 255 && D <= 255) {
            if (BaseSize < *returnSize + 1) {
              BaseSize *= 2;
              ReturnBuffer = (char **)realloc (ReturnBuffer, BaseSize * sizeof (char *));
            }
            Buffer = (char *)calloc (16, sizeof (char));
            ReturnBuffer[(*returnSize)++] = Buffer;
            Buffer = ValuetoStr (Buffer, A);
            *(Buffer++) = '.';
            Buffer = ValuetoStr (Buffer, B);
            *(Buffer++) = '.';
            Buffer = ValuetoStr (Buffer, C);
            *(Buffer++) = '.';
            Buffer = ValuetoStr (Buffer, D);
          }
        }
      }
    }
  }

  return ReturnBuffer;
}

void
PrintArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

int
main (
  void
  )
{
  int   ReturnSize;
  char  **ReturnBuffer;


  ReturnBuffer = restoreIpAddresses ("25525511135", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = restoreIpAddresses ("0000", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = restoreIpAddresses ("1111", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = restoreIpAddresses ("010010", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = restoreIpAddresses ("101023", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  return 0;
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

#if 0
typedef struct {
  char           Id[101];
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;


HASH_DATA *FindValue (char *Str) {
    HASH_DATA     *Data;

    HASH_FIND_STR (t, Str, Data);
    return Data;
}

HASH_DATA * AddValue (char *Str) {

  if(FindValue(Str) != NULL){
    return NULL;
  }

  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  strcpy (Data->Id, Str);
  HASH_ADD_STR(t, Id, Data);
  return Data;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

bool CheckSmall (char *s, char *Res) {

  for (int i = 0; s[i] != 0; i++) {
    if (s[i] < Res[i]) {
      return true;
    }
    if (s[i] > Res[i]) {
      return false;
    }
  }
  return false;
}

bool IsVisted (char *s, char *Res) {

  if (AddValue (s) == NULL) {
    return true;
  }

  if (CheckSmall (s, Res)) {
    strcpy (Res, s);
  }

  return false;
}

void AddStr (char *s, int a) {

 for (int i = 0; s[i] != 0; i += 2) {
   s[i + 1] += a;
   if (s[i + 1] > '9') {
     s[i + 1] -= 10;
   }
 }
}

void RotateStr (char *s, int Len, int b) {
  char  Temp[101];
  int   Offset;

  for (int i = 0; s[i] != 0; i++) {
    Offset = i + b >= Len ? i + b - Len : i + b;
    Temp[Offset] = s[i];
  }
  Temp[Len] = 0;
  strcpy (s, Temp);
}


void Dfs (char *s, char *Res, int Len, int a, int b) {

  if (IsVisted (s, Res)) {
    return;
  }
  AddStr (s, a);
  Dfs (s, Res, Len, a, b);
  RotateStr (s, Len, b);
  Dfs (s, Res, Len, a, b);
  AddStr (s, a);
  Dfs (s, Res, Len, a, b);
}


//
// You are given a string s of even length consisting of digits from 0 to 9, and two integers a and b.
//
// You can apply either of the following two operations any number of times and in any order on s:
//
// Add a to all odd indices of s (0-indexed). Digits post 9 are cycled back to 0. For example, if s = "3456"
// and a = 5, s becomes "3951".
// Rotate s to the right by b positions. For example, if s = "3456" and b = 1, s becomes "6345".
// Return the lexicographically smallest string you can obtain by applying the above operations any number of times on s.
//
// A string a is lexicographically smaller than a string b (of the same length) if in the first position where a and
// b differ, string a has a letter that appears earlier in the alphabet than the corresponding letter in b. For example,
// "0158" is lexicographically smaller than "0190" because the first position they differ is at the third letter, and '5'
// comes before '9'.
//
// Constraints:
//
// 2 <= s.length <= 100
// s.length is even.
// s consists of digits from 0 to 9 only.
// 1 <= a <= 9
// 1 <= b <= s.length - 1
//
// Runtime  157   ms  Beats  10.00%
// Memory   42.32 MB  Beats  -%
//
char* findLexSmallestString(char* s, int a, int b) {
  char   *Res;
  int    Len;

  Len = strlen (s);

  Res = malloc (strlen (s) + 1);
  strcpy (Res, s);
  t = NULL;
  Dfs (s, Res, Len, a, b);
  FreeHash ();
  return Res;
}

#endif

bool CheckSmall (char *s, char *Res) {

  for (int i = 0; s[i] != 0; i++) {
    if (s[i] < Res[i]) {
      return true;
    }
    if (s[i] > Res[i]) {
      return false;
    }
  }
  return false;
}

void AddStr (char *s, int n, int a, int start) {
  int minVal = 10, times = 0;
  for (int i = 0; i < 10; i++) {
    int added = ((s[start] - '0') + i * a) % 10;
    if (added < minVal) {
        minVal = added;
        times = i;
    }
  }
  for (int i = start; i < n; i += 2) {
    s[i] = '0' + ((s[i] - '0') + times * a) % 10;
  }
}

void RotateStr (char *s, int Len, int b) {
  int    Offset;
  char   Temp[101];

  for (int i = 0; s[i] != 0; i++) {
    Offset = i + b >= Len ? i + b - Len : i + b;
    Temp[Offset] = s[i];
  }
  Temp[Len] = 0;
  strcpy (s, Temp);
}


int Gcd (int a, int b) {
 return b > 0 ? Gcd (b, a % b) : a;
}

//
// You are given a string s of even length consisting of digits from 0 to 9, and two integers a and b.
//
// You can apply either of the following two operations any number of times and in any order on s:
//
// Add a to all odd indices of s (0-indexed). Digits post 9 are cycled back to 0. For example, if s = "3456"
// and a = 5, s becomes "3951".
// Rotate s to the right by b positions. For example, if s = "3456" and b = 1, s becomes "6345".
// Return the lexicographically smallest string you can obtain by applying the above operations any number of times on s.
//
// A string a is lexicographically smaller than a string b (of the same length) if in the first position where a and
// b differ, string a has a letter that appears earlier in the alphabet than the corresponding letter in b. For example,
// "0158" is lexicographically smaller than "0190" because the first position they differ is at the third letter, and '5'
// comes before '9'.
//
// Constraints:
//
// 2 <= s.length <= 100
// s.length is even.
// s consists of digits from 0 to 9 only.
// 1 <= a <= 9
// 1 <= b <= s.length - 1
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.60 MB  Beats  -%
//
char* findLexSmallestString(char* s, int a, int b) {
  char   *Res;
  int    Len;
  int    Cnt;

  Len = strlen (s);
  Res = malloc (strlen (s) + 1);
  strcpy (Res, s);
  Cnt = Len / Gcd (Len, b);
  for (int i = 0; i < Cnt; i++) {
    RotateStr (s, Len, b);
    AddStr (s, Len, a, 1);
    if (b % 2 != 0) {
      AddStr (s, Len, a, 0);
    }
    if (CheckSmall (s, Res)) {
      strcpy (Res, s);
    }
  }

  return Res;
}

int
main (
  void
  )
{
  char  *str1 = "5525";
  char  *str2 = "74";
  char  *str3 = "0011";
  char  *str4 = "43987654";
  char  *Res1 = "2050";
  char  *Res2 = "24";
  char  *Res3 = "0011";
  char  *Res4 = "00553311";
  char  *Res;

  //
  //Example 1:
  //
  //Input: s = "5525", a = 9, b = 2
  //Output: "2050"
  //Explanation: We can apply the following operations:
  //Start:  "5525"
  //Rotate: "2555"
  //Add:    "2454"
  //Add:    "2353"
  //Rotate: "5323"
  //Add:    "5222"
  //Add:    "5121"
  //Rotate: "2151"
  //Add:    "2050"
  //There is no way to obtain a string that is lexicographically smaller than "2050".
  //Example 2:
  //
  //Input: s = "74", a = 5, b = 1
  //Output: "24"
  //Explanation: We can apply the following operations:
  //Start:  "74"
  //Rotate: "47"
  //Add:    "42"
  //Rotate: "24"
  //There is no way to obtain a string that is lexicographically smaller than "24".
  //Example 3:
  //
  //Input: s = "0011", a = 4, b = 2
  //Output: "0011"
  //Explanation: There are no sequence of operations that will give us a lexicographically smaller string than "0011".
  //

  printf ("\n\n");


  Res = findLexSmallestString (str1, 9, 2);
  if (strcmp (Res, Res1) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", Res1, Res);
  }

  Res = findLexSmallestString (str2, 5, 1);
  if (strcmp (Res, Res2) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", Res2, Res);
  }

  Res = findLexSmallestString (str3, 4, 2);
  if (strcmp (Res, Res3) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", Res3, Res);
  }

  Res = findLexSmallestString (str4, 7, 3);
  if (strcmp (Res, Res4) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", Res4, Res);
  }
  return 0;
}
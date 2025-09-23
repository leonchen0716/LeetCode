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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

char * GetValue (char *Version, int *Val) {
  int Res;

  Res = 0;
  while (*Version != 0 && *Version != '.') {
    Res *= 10;
    Res += *Version - '0';
    Version++;
  }
  if (*Version == '.') {
    Version++;
  }
  *Val = Res;
  return Version;
}

//
// Given two version strings, version1 and version2, compare them. A version string consists of revisions separated by dots '.'.
// The value of the revision is its integer conversion ignoring leading zeros.
//
// To compare version strings, compare their revision values in left-to-right order. If one of the version strings has fewer revisions,
//   treat the missing revision values as 0.
//
// Return the following:
//
// If version1 < version2, return -1.
// If version1 > version2, return 1.
// Otherwise, return 0.
//
// Constraints:
//
// 1 <= version1.length, version2.length <= 500
// version1 and version2 only contain digits and '.'.
// version1 and version2 are valid version numbers.
// All the given revisions in version1 and version2 can be stored in a 32-bit integer.
//
int compareVersion(char* version1, char* version2) {
  int  Value1;
  int  Value2;

  while (*version1 != 0 ||  *version2 != 0) {
    version1 = GetValue (version1, &Value1);
    version2 = GetValue (version2, &Value2);
    if (Value1 > Value2) {
      return 1;
    } else if (Value1 < Value2) {
      return -1;
    }
  }
  return 0;
}

int
main (
  void
  )
{
  int Result;
  //
  // Example 1:
  //
  // Input: version1 = "1.2", version2 = "1.10"
  //
  // Output: -1
  //
  // Explanation:
  //
  // version1's second revision is "2" and version2's second revision is "10": 2 < 10, so version1 < version2.
  //
  // Example 2:
  //
  // Input: version1 = "1.01", version2 = "1.001"
  //
  // Output: 0
  //
  // Explanation:
  //
  // Ignoring leading zeroes, both "01" and "001" represent the same integer "1".
  //
  // Example 3:
  //
  // Input: version1 = "1.0", version2 = "1.0.0.0"
  //
  // Output: 0
  //
  // Explanation:
  //
  // version1 has less revisions, which means every missing revision are treated as "0".
  //
  printf ("\n\n");
  Result = compareVersion ("1.2", "1.10");
  if (Result == -1) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n", -1, Result);
  }

  Result = compareVersion ("1.01", "1.001");
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n", 0, Result);
  }

  Result = compareVersion ("1.0", "1.0.0.0");
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n", 0, Result);
  }

  return 0;
}
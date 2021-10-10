#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


int  mBadVersion;

// The API isBadVersion is defined for you.
bool isBadVersion(int version) {
  if (version >= mBadVersion) {
    return true;
  }
  return false;

}

//
// You are a product manager and currently leading a team to develop a
// new product. Unfortunately, the latest version of your product fails
// the quality check. Since each version is developed based on the
// previous version, all the versions after a bad version are also bad.
//
// Suppose you have n versions [1, 2, ..., n] and you want to find out
// the first bad one, which causes all the following ones to be bad.
//
// You are given an API bool isBadVersion(version) which returns whether
// version is bad. Implement a function to find the first bad version.
// You should minimize the number of calls to the API.
//
// Input: n = 5, bad = 4
// Output: 4
// Explanation:
// call isBadVersion(3) -> false
// call isBadVersion(5) -> true
// call isBadVersion(4) -> true
// Then 4 is the first bad version.
//
// Input: n = 1, bad = 1
// Output: 1
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int firstBadVersion(int n) {
  int  Left;
  int  Right;
  int  Mid;

  Left  = 1;
  Right = n;
  while (Left <= Right) {
    Mid = Left + (Right - Left) / 2;
    if (isBadVersion (Mid)) {
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return Left;
}

int
main (
  void
  )
{

  mBadVersion = 4;
  printf ("The first bad version is %d\n", firstBadVersion (60));
  mBadVersion = 1;
  printf ("The first bad version is %d\n", firstBadVersion (1));
  printf ("The first bad version is %d\n", firstBadVersion (78));
}




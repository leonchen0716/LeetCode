#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//#include "uthash.h"



#define SWAP_PTR(a,b) {int *c; c = a; a = b; b = c;}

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
PrintArrayL (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}


PrintTwoDimensionalArray (long long  ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3lld", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}


#define  MOD 1000000007

long long ** CreateMap (void) {
  int         Index;
  long long   **Buffer;

  Buffer = malloc (26 * sizeof(long long *));
  for (Index = 0; Index < 26; Index++) {
    Buffer[Index] = calloc (26, sizeof(long long));
  }
  return Buffer;
}

void FreeMap (long long **Map) {
  int         Index;

  for (Index = 0; Index < 26; Index++) {
    free(Map[Index]);
  }
  free (Map);
}

long long **Multiply (long long  **Mat1, long long  **Mat2) {
  long long  **Record;
  int        i, j, k;

  Record = CreateMap ();
  for (i = 0; i < 26; i++) {
    for (k = 0; k < 26; k++) {
      if (Mat1[i][k] == 0) {
        continue;
      }
      for (j = 0; j < 26; j++) {
        Record[i][j] = (Record[i][j] + Mat1[i][k] * Mat2[k][j]) % MOD;
      }
    }
  }
  return Record;
}


long long ** QuickMul (long long  **Mat, int t) {
  long long  **Record;
  int        Row;
  int        Col;

  Record = CreateMap ();
  for (Row = 0; Row < 26; Row++) {
    Record[Row][Row]= 1L;
  }
  while (t != 0) {
    if ((t & 1) == 1) {
      Record = Multiply (Record, Mat);
    }
    Mat = Multiply (Mat, Mat);
    t >>= 1;
  }
  return Record;
}



//
//
// You are given a string s consisting of lowercase English letters, an integer t representing the
// number of transformations to perform, and an array nums of size 26. In one transformation, every
// character in s is replaced according to the following rules:
//
// Replace s[i] with the next nums[s[i] - 'a'] consecutive characters in the alphabet. For example,
// if s[i] = 'a'  and nums[0] = 3, the character 'a' transforms into the next 3 consecutive characters
// ahead of it, which results in "bcd".
// The transformation wraps around the alphabet if it exceeds 'z'. For example, if s[i] = 'y' and
// nums[24] = 3, the character 'y' transforms into the next 3 consecutive characters ahead of it,
// which results in "zab".
// Return the length of the resulting string after exactly t transformations.
//
// Since the answer may be very large, return it modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters.
// 1 <= t <= 10^9
// nums.length == 26
// 1 <= nums[i] <= 25
//
// Runtime 111    ms  Beats  100.00%
// Memory  51.55  MB  Beats
 //
int lengthAfterTransformations(char* s, int t, int* nums, int numsSize) {
  long long   *Cnt;
  long long  *NewCnt;
  int  Index;
  int  NIndex;
  int  Offset;
  int  Mod = 1000000007;
  long long  Res;
  long long  **Record;
  long long  **Result;

  //
  // refer to https://leetcode.com/problems/total-characters-in-string-after-transformations-ii/solutions/6742692/complete-walkthrough-matrix-exponentiati-eiuw/
  //
  Record = CreateMap ();
  for (Index = 0; Index < 26; Index++) {
    for (NIndex  = 0; NIndex < nums[Index]; NIndex++) {
      Offset = (Index + 1 + NIndex) % 26;
      Record[Index][Offset] = 1;
    }
  }
//  PrintTwoDimensionalArray (Record, 26, 26);
  Result = QuickMul (Record, t);
//  PrintTwoDimensionalArray (Result, 26, 26);
  //
  // Using DP to resolve this problem.
  //
  Cnt  = calloc (26, sizeof(long long));
  //
  // calculate the count of every character.
  //
  for (Index = 0; s[Index] != 0; Index++) {
    Cnt[s[Index] - 'a']++;
  }
//  PrintArrayL (Cnt, 26);
  NewCnt  = calloc (26, sizeof(long long));
  for (Index = 0; Index < 26; Index++) {
    for (NIndex  = 0; NIndex < 26; NIndex++) {
      NewCnt[NIndex] = (NewCnt[NIndex] + Cnt[Index] * Result[Index][NIndex]) % MOD;
    }
  }

  Res = 0;
  for (Index = 0; Index < 26; Index++) {
    Res += NewCnt[Index];
  }
  Res %= MOD;

  return Res;
}


int
main (
  void
  )
{

  int Result;
  int Num1[] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2};
  int Num2[] = {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};

  // Example 1:
  //
  // Input: s = "abcyy", t = 2, nums = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2]
  //
  // Output: 7
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  //
  // 'a' becomes 'b' as nums[0] == 1
  // 'b' becomes 'c' as nums[1] == 1
  // 'c' becomes 'd' as nums[2] == 1
  // 'y' becomes 'z' as nums[24] == 1
  // 'y' becomes 'z' as nums[24] == 1
  // String after the first transformation: "bcdzz"
  // Second Transformation (t = 2):
  //
  // 'b' becomes 'c' as nums[1] == 1
  // 'c' becomes 'd' as nums[2] == 1
  // 'd' becomes 'e' as nums[3] == 1
  // 'z' becomes 'ab' as nums[25] == 2
  // 'z' becomes 'ab' as nums[25] == 2
  // String after the second transformation: "cdeabab"
  // Final Length of the string: The string is "cdeabab", which has 7 characters.
  //
  // Example 2:
  //
  // Input: s = "azbk", t = 1, nums = [2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2]
  //
  // Output: 8
  //
  // Explanation:
  //
  // First Transformation (t = 1):
  //
  // 'a' becomes 'bc' as nums[0] == 2
  // 'z' becomes 'ab' as nums[25] == 2
  // 'b' becomes 'cd' as nums[1] == 2
  // 'k' becomes 'lm' as nums[10] == 2
  // String after the first transformation: "bcabcdlm"
  // Final Length of the string: The string is "bcabcdlm", which has 8 characters.
  //
  printf ("\n\n");


  Result = lengthAfterTransformations ("abcyy", 2, Num1, sizeof(Num1) / sizeof(int));

  if (Result == 7) {
    printf ("The lengthAfterTransformations is 7 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 7 but the result is %d so it is failed.\n", Result);
  }

  Result = lengthAfterTransformations ("azbk", 1, Num2, sizeof(Num2) / sizeof(int));

  if (Result == 8) {
    printf ("The lengthAfterTransformations is 8 and result is passed.\n");
  } else {
    printf ("The lengthAfterTransformations expected value is 8 but the result is %d so it is failed.\n", Result);
  }


}
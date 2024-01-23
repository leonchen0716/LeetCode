#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Given an input string s and a pattern p, implement regular expression matching with support for '.' and '*' where:
// '.' Matches any single character.
// '*' Matches zero or more of the preceding element.
// The matching should cover the entire input string (not partial).
//
// Runtime: 7 ms
// Memory Usage: 6.1 MB
//
bool isMatch(char *s , char *p) {
  int  LenS;
  int  LenP;
  bool **Dp;
  int  Row;
  int  Col;
  char CurS;
  char CurP;
  char PreP;
  bool Res;
  int  Index;
  //
  // Rewrite the solution again. Because I am struggling the index of previous solutions and it's hard to
  // understand the algrorithm. Copy the explaination from
  // https://leetcode.com/problems/regular-expression-matching/discuss/5651/Easy-DP-Java-Solution-with-detailed-Explanation
  //
  LenS = strlen (s);
  LenP = strlen (p);

  //
  // Using pointer to a pointer
  //
  Dp = malloc ((LenS + 1) * sizeof (bool *));
  for(Index = 0; Index < LenS + 1; Index++) {
    Dp[Index] = calloc (LenP + 1, sizeof (bool));
  }
  //
  // initialization:
  // 1. M[0][0] = true, since empty string matches empty pattern
  //
  Dp[0][0] = true;

  //
	// 2. M[i][0] = false(which is default value of the boolean array) since empty pattern cannot match non-empty string
	// 3. M[0][j]: what pattern matches empty string ""? It should be #*#*#*#*..., or (#*)* if allow me to represent regex using regex :P,
	// and for this case we need to check manually:
  // as we can see, the length of pattern should be even && the character at the even position should be *,
	// thus for odd length, M[0][j] = false which is default. So we can just skip the odd position, i.e. j starts from 2, the interval of j is also 2.
	// and notice that the length of repeat sub-pattern #* is only 2, we can just make use of M[0][j - 2] rather than scanning j length each time
	// for checking if it matches #*#*#*#*.
	//
  for (Col = 2; Col <= LenP; Col++) {
    if (p[Col - 1] == '*' && Dp[0][Col - 2]) {
      Dp[0][Col] = true;
    }
  }
  //
  // Induction rule is very similar to edit distance, where we also consider from the end. And it is based on what character in the pattern we meet.
  // 1. if p.charAt(j) == s.charAt(i), M[i][j] = M[i - 1][j - 1]
  //    ######a(i)
  //    ####a(j)
  // 2. if p.charAt(j) == '.', M[i][j] = M[i - 1][j - 1]
  // 	  #######a(i)
  //    ####.(j)
  // 3. if p.charAt(j) == '*':
  //    1. if p.charAt(j - 1) != '.' && p.charAt(j - 1) != s.charAt(i), then b* is counted as empty. M[i][j] = M[i][j - 2]
  //       #####a(i)
  //       ####b*(j)
  //    2.if p.charAt(j - 1) == '.' || p.charAt(j - 1) == s.charAt(i):
  //       ######a(i)
  //       ####.*(j)
  //
  // 	  	 #####a(i)
  //    	 ###a*(j)
  //      2.1 if p.charAt(j - 1) is counted as empty, then M[i][j] = M[i][j - 2]
  //      2.2 if counted as one, then M[i][j] = M[i - 1][j - 2] <--- needn't check this.
  //      2.3 if counted as multiple, then M[i][j] = M[i - 1][j] (multiple is 1 to n) so if M[i - 1][j - 2] is true, M[i - 1][j] must be true.
  //
  // recap:
  // M[i][j] = M[i - 1][j - 1]
  // M[i][j] = M[i - 1][j - 1]
  // M[i][j] = M[i][j - 2]
  // M[i][j] = M[i][j - 2]
  // M[i][j] = M[i - 1][j - 2] <--- This condition can be removed.
  // M[i][j] = M[i - 1][j]
  // Observation: from above, we can see to get M[i][j], we need to know previous elements in M, i.e. we need to compute them first.
  // which determines i goes from 1 to m - 1, j goes from 1 to n + 1
  //

  //
  //  Clarify the '*' pattern case. Multiple case (1 to n) must include single case.
  //  You can find Row 2 col 3 is true (single case) and the both single case ([1,1]) and multiple case ([1,3]) is true.
  //  Therefore, we only need check multiple case for this.
  //
  //       0    1    2    3    4
  //            a    b    *    c
  //   0   1    0    0    0    0
  //   1 a 0    1    0    1    0
  //   2 b 0    0    1    1    0
  //   3 b 0    0    0    1    0
  //   4 c 0    0    0    0    1
  //

  for (Row = 1; Row <= LenS; Row++) {
    for (Col = 1; Col <= LenP; Col++) {
      CurS = s[Row - 1];
      CurP = p[Col -1];
      if (CurS == CurP || CurP == '.') {
        Dp[Row][Col] =  Dp[Row - 1][Col - 1];
      } else if (CurP == '*') {
        PreP = p[Col -2];
        if (PreP != CurS && PreP != '.') {
          Dp[Row][Col] =  Dp[Row][Col - 2];
        } else {
          Dp[Row][Col] =  Dp[Row][Col - 2] || Dp[Row - 1][Col];
        }
      }
    }
  }
  Res = Dp[LenS][LenP];

  for(Index = 0; Index < LenS + 1; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Res;
}

main (
  void
  )
{
//  printf ("test\n");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "aa") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "a") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "a*") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aaaaaaaaaa", "a*") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "a*a") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("mississssippi", "mis*is*ip*.") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aaa", "aaaa") ? "Yes" : "Not");

}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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

void Shorten(char *s,char * t)
{
    bool exist[256]={0};
    for(; *t; t++)
        exist[*t] = true;
    char *ptr = s;
    while(*s)
        if(exist[*(s++)])
            *(ptr++) = *(s-1);
    *ptr = 0;
}

//
// Given two strings s and t, return the number of distinct subsequences of s which equals t.
//
// A string's subsequence is a new string formed from the original string by deleting some (can be none)
// of the characters without disturbing the remaining characters' relative positions. (i.e., "ACE" is a
// subsequence of "ABCDE" while "AEC" is not).
//
// It is guaranteed the answer fits on a 32-bit signed integer.
//
// Input: s = "rabbbit", t = "rabbit"
// Output: 3
// Explanation:
// As shown below, there are 3 ways you can generate "rabbit" from S.
// rabbbit
// rabbbit
// rabbbit
//
//       r  a  b  b  i  t
//    1  0  0  0  0  0  0
// r  1  1  0  0  0  0  0
// a  1  1  1  0  0  0  0
// b  1  1  1  1  0  0  0
// b  1  1  1  2  1  0  0
// b  1  1  1  3  3  0  0
// i  1  1  1  3  3  3  0
// t  1  1  1  3  3  3  3
//
// 1. Any source string want to become empty string, it should be one case, delete all characters
//    (so first column is all 1)
// 2. If source stirng and test is the same, we consider it is one case. (no change)
// 3. If a source[i] and test[j] is different, we can use the Dp[i - 1][j] result directly.
//    it should be the case we only can delete source[i] to make these two string match.
//    "rab" -> "ra" is same with "ra" -> "ra"
// 4. If a source[i] and test[j] is same, we can use Dp[i - 1][j] + Dp[i - 1][j - 1]
//    We have two different cases.
//    (1) delete the source[i] to make these two string match. (Dp[i - 1][j])
//    (2) Not delete the source[i] but skip compare the source[i] and test[j] because these two
//        characters are the same. (Dp[i - 1][j - 1])
//    "rabb" -> "rab" is same with "rab" -> "rab" + "rab" -> "ra"
//
//
// Advanced skill.
// 1. All of the characters in the Source string but not in the test stirng can be removed because
//    all of them must be removed to make the source string can be translate to test string.
// 2. Can simplify the double-dimensional array to array because we only need use [i - 1][j - 1] case.
//    We can store it before entering for loop. (The method isn't suitable here)
//
// Runtime 2 ms
// Beats 100.00% of users with C
// Memory 6.21 MB
// Beats 94.90% of users with C
//
int numDistinct(char * s, char * t){
  int  SourceLen;
  int  TestLen;
  unsigned int  **Dp;
  int  Index;
  int  Row;
  int  Col;

  //
  // NOTE: 1. The count is very large even using long long is still overflow.
  //       2. I use special case to hanlde the test case will cause overflow.
  //          "if (strcmp (s, t) != 0 && SourceLen == TestLen) {"
  //       3. Maybe we should change from long long to unsigned long long to prevent
  //          from overflow.
  //       Conclusion: I don't like the test case to test overflow case. I cannot learn
  //                   anything from these test cases. Just annoying me to write sepcial
  //                   case to handle it.
  //
  //
  Shorten (s, t);
  SourceLen = strlen (s);
  TestLen   = strlen (t);
  if (SourceLen < TestLen) {
    return 0;
  }
  if (strcmp (s, t) == 0) {
//    printf ("return from two string is identical\n");
    return 1;
  }
  if (strcmp (s, t) != 0 && SourceLen == TestLen) {
//    printf ("return from two string len is the same to contain is the same\n");
    return 0;
  }
//  printf ("The SourceLen is %d and TestLen is %d", SourceLen, TestLen);
  Dp = (unsigned int **)malloc ((SourceLen + 1) * sizeof (unsigned int *));
  for (Index = 0; Index < SourceLen + 1; Index++) {
    Dp[Index] = calloc (TestLen + 1, sizeof (unsigned int));
    Dp[Index][0] = 1;
  }
  for (Row = 1; Row <= SourceLen; Row++) {
    for (Col = 1; Col <= TestLen; Col++) {
      if (s[Row - 1] == t[Col - 1]) {
        Dp[Row][Col] = Dp[Row - 1][Col] + Dp[Row - 1][Col - 1];
      } else {
        Dp[Row][Col] = Dp[Row - 1][Col];
      }
    }
  }
//  PrintTwoDimensionalArray (Dp, SourceLen + 1, TestLen + 1);
  return Dp[SourceLen][TestLen];
}

int
main (
  void
  )
{
  char *s1 = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
  char *s2 = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";


//  printf (" the numDistinct is %d\n", numDistinct ("rabbbit", "rabbit"));
  printf (" the numDistinct is %d\n", numDistinct ("xslledayhxhadmctrliaxqpokyezcfhzaskeykchkmhpyjipxtsuljkwkovmvelvwxzwieeuqnjozrfwmzsylcwvsthnxujvrkszqwtglewkycikdaiocglwzukwovsghkhyidevhbgffoqkpabthmqihcfxxzdejletqjoxmwftlxfcxgxgvpperwbqvhxgsbbkmphyomtbjzdjhcrcsggleiczpbfjcgtpycpmrjnckslrwduqlccqmgrdhxolfjafmsrfdghnatexyanldrdpxvvgujsztuffoymrfteholgonuaqndinadtumnuhkboyzaqguwqijwxxszngextfcozpetyownmyneehdwqmtpjloztswmzzdzqhuoxrblppqvyvsqhnhryvqsqogpnlqfulurexdtovqpqkfxxnqykgscxaskmksivoazlducanrqxynxlgvwonalpsyddqmaemcrrwvrjmjjnygyebwtqxehrclwsxzylbqexnxjcgspeynlbmetlkacnnbhmaizbadynajpibepbuacggxrqavfnwpcwxbzxfymhjcslghmajrirqzjqxpgtgisfjreqrqabssobbadmtmdknmakdigjqyqcruujlwmfoagrckdwyiglviyyrekjealvvigiesnvuumxgsveadrxlpwetioxibtdjblowblqvzpbrmhupyrdophjxvhgzclidzybajuxllacyhyphssvhcffxonysahvzhzbttyeeyiefhunbokiqrpqfcoxdxvefugapeevdoakxwzykmhbdytjbhigffkmbqmqxsoaiomgmmgwapzdosorcxxhejvgajyzdmzlcntqbapbpofdjtulstuzdrffafedufqwsknumcxbschdybosxkrabyfdejgyozwillcxpcaiehlelczioskqtptzaczobvyojdlyflilvwqgyrqmjaeepydrcchfyftjighntqzoo", "rwmimatmhydhbujebqehjprrwfkoebcxxqfktayaaeheys"));
//"xslledayhxhadmctrliaxqpokyezcfhzaskeykchkmhpyjipxtsuljkwkovmvelvwxzwieeuqnjozrfwmzsylcwvsthnxujvrkszqwtglewkycikdaiocglwzukwovsghkhyidevhbgffoqkpabthmqihcfxxzdejletqjoxmwftlxfcxgxgvpperwbqvhxgsbbkmphyomtbjzdjhcrcsggleiczpbfjcgtpycpmrjnckslrwduqlccqmgrdhxolfjafmsrfdghnatexyanldrdpxvvgujsztuffoymrfteholgonuaqndinadtumnuhkboyzaqguwqijwxxszngextfcozpetyownmyneehdwqmtpjloztswmzzdzqhuoxrblppqvyvsqhnhryvqsqogpnlqfulurexdtovqpqkfxxnqykgscxaskmksivoazlducanrqxynxlgvwonalpsyddqmaemcrrwvrjmjjnygyebwtqxehrclwsxzylbqexnxjcgspeynlbmetlkacnnbhmaizbadynajpibepbuacggxrqavfnwpcwxbzxfymhjcslghmajrirqzjqxpgtgisfjreqrqabssobbadmtmdknmakdigjqyqcruujlwmfoagrckdwyiglviyyrekjealvvigiesnvuumxgsveadrxlpwetioxibtdjblowblqvzpbrmhupyrdophjxvhgzclidzybajuxllacyhyphssvhcffxonysahvzhzbttyeeyiefhunbokiqrpqfcoxdxvefugapeevdoakxwzykmhbdytjbhigffkmbqmqxsoaiomgmmgwapzdosorcxxhejvgajyzdmzlcntqbapbpofdjtulstuzdrffafedufqwsknumcxbschdybosxkrabyfdejgyozwillcxpcaiehlelczioskqtptzaczobvyojdlyflilvwqgyrqmjaeepydrcchfyftjighntqzoo"
//"rwmimatmhydhbujebqehjprrwfkoebcxxqfktayaaeheys"
  printf (" the numDistinct is %d\n", numDistinct (s1, s2));

}
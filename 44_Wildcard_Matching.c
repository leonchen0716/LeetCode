#include <stdio.h>
#include <stdbool.h>


////
//// Recursion version
//// Using divide and conque.
//// Failed:
//// The method will cause Time Limit Exceeded so need change to use dynamic programing
//// for this case.
////
//bool isMatch(char *s , char *p) {
//    if (strlen (p) == 0) {
//      return (bool) (strlen (s) == 0);
//    }
//    if (p[0] != '*') {
//      if (strlen (s) == 0) {
//        return false;
//      }
//      return (s[0] == p[0] || p[0] == '?') && isMatch(&s[1], &p[1]);
//    }
//    while (strlen (s) != 0) {
//      if (isMatch(s, &p[1])) {
//        return true;
//      }
//      s += 1;
//    }
//    return isMatch(s, &p[1]);
//}


////
//// Using dynamic program method to do this.
//// and using two dimensional array to store the test result.
////
//bool isMatch(char * s, char * p){
//  bool **dp;
//  int  LenS;
//  int  LenP;
//  int  Index;
//  int  IndexC;
//  bool Result;
//  LenS = strlen (s);
//  LenP = strlen (p);
//
//  //
//  // Using pointer to a pointer
//  //
//  dp = (bool **) malloc ((LenS + 1) * sizeof (bool *));
//  for(Index = 0; Index < LenS + 1; Index++) {
//    dp[Index] = (bool *) malloc (LenP + 1);
//  }
//
//  for (Index = 0; Index <= LenS; Index++) {
//    for (IndexC = 0 ; IndexC <= LenP ; ++IndexC ) {
//     dp[Index][IndexC] = 0;
//    }
//  }
//
//
//  dp[0][0] = true;
//  for(Index = 0 ; Index <= LenS ; ++Index) {
//    for(IndexC = 1 ; IndexC <= LenP ; ++IndexC ) {
//      if (p[IndexC - 1] == '*') {
//        dp[Index][IndexC] = (dp[Index][IndexC - 1] || (Index && dp[Index - 1][IndexC]));
//      } else {
//        dp[Index][IndexC] = (Index && dp[Index - 1][IndexC - 1] && (s[Index - 1] == p[IndexC - 1] || p[IndexC - 1] == '?'));
//      }
//    }
//  }
//  Result = dp[LenS][LenP];
//  for(Index = 0; Index < LenS + 1; Index++) {
//    free (dp[Index]);
//  }
//  free (dp);
//  return Result;
//}

//
// Using dynamic program method to do this.
// and an array to store the test result.
// The method is optimized form dynamic program method using two
// two dimensional array
//
bool isMatch(char *s , char *p) {
  int  SizeP;
  int  SizeS;
  bool *Cur;
  int  Index;
  int  IndexC;
  bool Temp;
  bool Pre;
  bool Result;

  SizeP = strlen (p) + 1;
  SizeS = strlen (s) + 1;
  Cur = (bool *) malloc (SizeP);
  memset (Cur, 0, SizeP);

  for (Index = 0; Index < SizeS; Index++) {
      Pre = Cur[0];
      Cur[0] = (bool)!Index;
      for (IndexC = 1; IndexC < SizeP; IndexC++) {
          bool Temp = Cur[IndexC];
          if (p[IndexC - 1] == '*') {
              Cur[IndexC] = Cur[IndexC - 1] || (Index && Cur[IndexC]);
          } else {
              Cur[IndexC] = Index && Pre && (s[Index - 1] == p[IndexC - 1] || p[IndexC - 1] == '?');
          }
          Pre = Temp;
      }
  }

  Result = Cur[SizeP - 1];
  free (Cur);
  return Result;
}

//
// TODO: need check the algorithm of this implementation.
//
////
//// sample 4 ms submission (Copy from leetcode).
//// The solution needn't use either DP or recursion and very fast.
//// Need check the algorithm and how to achieve this.
////
//bool isMatch(const char *s, const char *p) {
//       const char* star=NULL;
//       const char* ss=s;
//       while (*s){
//           //advancing both pointers when (both characters match) or ('?' found in pattern)
//           //note that *p will not advance beyond its length
//           if ((*p=='?')||(*p==*s)){s++;p++;continue;}
//
//           // * found in pattern, track index of *, only advancing pattern pointer
//           if (*p=='*'){star=p++; ss=s;continue;}
//
//           //current characters didn't match, last pattern pointer was *, current pattern pointer is not *
//           //only advancing pattern pointer
//           if (star){ p = star+1; s=++ss;continue;}
//
//          //current pattern pointer is not star, last patter pointer was not *
//          //characters do not match
//           return false;
//       }
//
//      //check for remaining characters in pattern
//       while (*p=='*'){p++;}
//
//       return !*p;
//}

void
main (
  void
  )
{
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "*") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "aa") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("aa", "a") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("cb", "?a") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("adceb", "*a*b") ? "Yes" : "Not");
  printf ("First exmaple is match ? %s\n", isMatch ("acdcb", "a*c?b") ? "Yes" : "Not");


}
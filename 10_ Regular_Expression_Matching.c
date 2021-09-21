#include <stdio.h>
#include <stdbool.h>

PrintResult (bool **dp, int LenS, int LenP) {
 int       Index;
 int       IndexC;


  for (Index = 0; Index <= LenS; Index++) {
    printf ("\n");
    for (IndexC = 0 ; IndexC <= LenP ; ++IndexC ) {
    printf ("%03d    ", dp[Index][IndexC] == 0 ? 0 : 1);
    }
  }
  printf ("\n");
}

//
// Using dynamic program method to do this.
// and using two dimensional array to store the test result.
//
bool isMatch2(char * s, char * p){
  bool **dp;
  int  LenS;
  int  LenP;
//  char *Ptr;
  int  Index;
  int  IndexC;
  bool Result;
  LenS = strlen (s);
  LenP = strlen (p);

  //
  // Using pointer to a pointer
  //
  dp = (bool **) malloc ((LenS + 1) * sizeof (bool *));
  for(Index = 0; Index < LenS + 1; Index++) {
    dp[Index] = (bool *) malloc (LenP + 1);
  }
//  //
//  // Using double pointer and one malloc call
//  //
//  dp = (char **) malloc ((sizeof (char *) * LenS + 1) + (LenS + 1) * (LenP + 1));
//  Ptr = (char *)(dp + LenS + 1);
//  for(Index = 0; Index < LenS + 1; Index++) {
//    dp[Index] = (Ptr + (LenP + 1) * Index);
//  }

  for (Index = 0; Index <= LenS; Index++) {
    for (IndexC = 0 ; IndexC <= LenP ; ++IndexC ) {
     dp[Index][IndexC] = 0;
    }
  }

//  PrintResult (dp, LenS, LenP);

  dp[0][0] = true;
  for(Index = 0 ; Index <= LenS ; ++Index) {
    for(IndexC = 1 ; IndexC <= LenP ; ++IndexC ) {
      if (p[IndexC - 1] == '*') {
        //
        // dp[i][j] = dp[i][j - 2], if p[j - 1] == '*' and the pattern repeats for 0 time;
        // dp[i][j] = dp[i - 1][j] && (s[i - 1] == p[j - 2] || p[j - 2] == '.'), if p[j - 1] == '*'
        // and the pattern repeats for at least 1 time.
        //
        dp[Index][IndexC] = (dp[Index][IndexC - 2] || (Index && dp[Index - 1][IndexC] && (s[Index - 1] == p[IndexC - 2] || p[IndexC - 2] == '.')));
//        printf ("1.dp[%02d][%02d] is %02d\n", Index, IndexC, dp[Index][IndexC] == 0 ? 0 : 1);
//        PrintResult (dp, LenS, LenP);
      } else {
        //
        // dp[i][j] = dp[i - 1][j - 1], if p[j - 1] != '*' && (s[i - 1] == p[j - 1] || p[j - 1] == '.');
        //
        dp[Index][IndexC] = (Index && dp[Index - 1][IndexC - 1] && (s[Index - 1] == p[IndexC - 1] || p[IndexC - 1] == '.'));
//        printf ("2.dp[%02d][%02d] is %02d\n",  Index, IndexC, dp[Index][IndexC] == 0 ? 0 : 1);
//        PrintResult (dp, LenS, LenP);
      }
    }
  }
  printf ("\n============Start print all result============");
  PrintResult (dp, LenS, LenP);
  Result = dp[LenS][LenP];
  for(Index = 0; Index < LenS + 1; Index++) {
    free (dp[Index]);
  }
  free (dp);
  return Result;
}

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
//      printf ("Cur[0] is %02d, pre is %d \n", Cur[0] == 0 ? 0 : 1, Pre == 0 ? 0 : 1);
      for (IndexC = 1; IndexC < SizeP; IndexC++) {
          bool Temp = Cur[IndexC];
          if (p[IndexC - 1] == '*') {
              Cur[IndexC] = Cur[IndexC - 2] || (Index && Cur[IndexC] && (s[Index - 1] == p[IndexC - 2] || p[IndexC - 2] == '.'));
//              printf ("1.Cur[%02d] is %02d\n", IndexC, Cur[IndexC] == 0 ? 0 : 1);
          } else {
              Cur[IndexC] = Index && Pre && (s[Index - 1] == p[IndexC - 1] || p[IndexC - 1] == '.');
//              printf ("2.Cur[%02d] is %02d\n", IndexC, Cur[IndexC] == 0 ? 0 : 1);
          }
          Pre = Temp;
      }
//      for (IndexC = 0; IndexC < SizeP; IndexC++) {
//        printf ("%03d    ", Cur[IndexC] == 0 ? 0 : 1);
//      }
//      printf ("\n");
  }

//  printf ("\n============Start print all result============\n");
//  for (IndexC = 0; IndexC < SizeP; IndexC++) {
//    printf ("%03d    ", Cur[IndexC] == 0 ? 0 : 1);
//  }
//  printf ("\n");
  Result = Cur[SizeP - 1];
  free (Cur);
  return Result;

}
//
// Recursion version
// Using divide and conque.
//
bool isMatch5(char *s , char *p) {
    printf ("Call function with %-15s string and %-15s pattern\n", s, p);
    if (strlen (p) == 0) {
      return (bool) (strlen (s) == 0);
    }
    if (strlen (p) == 1) {
      return (strlen (s) == 1 && (s[0] == p[0] || p[0] == '.'));
    }
    if (p[1] != '*') {
      if (strlen (s) == 0) {
        return false;
      }
      return (s[0] == p[0] || p[0] == '.') && isMatch(&s[1], &p[1]);
    }
    while (strlen (s) != 0 && (s[0] == p[0] || p[0] == '.')) {
      if (isMatch(s, &p[2])) {
        return true;
      }
      s += 1;
    }
    return isMatch(s, &p[2]);

}
bool isMatch4(char *s , char *p) {
  if (strlen (p) == 0) {
    return (bool) (strlen (s) == 0);
  }
  if (strlen (p) > 1 && p[1] == '*') {
     return isMatch(s, &p[2]) || (strlen (s) != 0 && (s[0] == p[0] || p[0] == '.') && isMatch(&s[1], p));
  } else {
    return strlen (s) != 0 && (s[0] == p[0] || p[0] == '.') && isMatch(&s[1], &p[1]);
  }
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
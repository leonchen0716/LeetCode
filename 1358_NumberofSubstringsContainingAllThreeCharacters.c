#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
//
// Given a string s consisting only of characters a, b and c.
// Return the number of substrings containing at least one occurrence of all these characters a, b and c.
//
// Runtime: 15 ms         beats: 12.50%
// Memory Usage: 6.1 MB   beats: 87.50%
//
int numberOfSubstrings(char* s) {
  int Len;
  int Index;
  int CIndex;
  int TotalSubStings;
  int Value;

  //
  // Solution is implemented by myself.
  //
  Len            = strlen (s);
  TotalSubStings = 0;
  for (Index = 0; Index + 3 <= Len; Index++) {
    Value = 0;
    for (CIndex = Index; CIndex < Len; CIndex++) {
      Value |= (1 << (s[CIndex] - 'a'));
      if (Value == 7) {
        TotalSubStings += (Len - CIndex);
        printf ("TotalSubStings is %d\n", TotalSubStings);
        break;
      }
    }
  }
  return TotalSubStings;
}
#endif
#if 0
//
// Given a string s consisting only of characters a, b and c.
// Return the number of substrings containing at least one occurrence of all these characters a, b and c.
//
// Runtime: 12 ms         beats: 25.00%
// Memory Usage: 8.76 MB  beats: 12.50%
//
int numberOfSubstrings(char* s) {
  int Len;
  int Index;
  int SubStrings;
  int TotalSubStings;
  int Chars[3] = {0};

  //
  // Refere to the solution from
  // https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/solutions/516977/java-c-python-easy-and-concise/?envType=daily-question&envId=2025-03-11
  // The solution is better my original solution.
  //
  Len            = strlen (s);
  TotalSubStings = 0;
  SubStrings     = 0;
  for (Index = 0; Index < Len; Index++) {
    Chars[s[Index] - 'a']++;
    while (Chars[0] != 0 && Chars[1] != 0 && Chars[2] != 0) {
      Chars[s[SubStrings++] - 'a']--;
    }
    TotalSubStings += SubStrings;
  }
  return TotalSubStings;
}
#endif

#if 1
int MyMin (int a, int b, int c) {
  int min;

  min = a < b ? a : b;
  return  min < c ? min : c;
}

//
// Given a string s consisting only of characters a, b and c.
// Return the number of substrings containing at least one occurrence of all these characters a, b and c.
//
// Runtime: 1 ms          beats: 100.00%
// Memory Usage: 8.60 MB  beats: 87.50%
//
int numberOfSubstrings(char* s) {
  int Len;
  int Index;
  int TotalSubStings;
  int Chars[3] = {-1, -1, -1};

  //
  // Refere to the solution from
  // https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/solutions/516977/java-c-python-easy-and-concise/?envType=daily-question&envId=2025-03-11
  // The solution is better my original solution.
  //
  Len            = strlen (s);
  TotalSubStings = 0;
  for (Index = 0; Index < Len; Index++) {
    Chars[s[Index] - 'a'] = Index;
    TotalSubStings += (1 + MyMin (Chars[0], Chars[1], Chars[2]));
  }
  return TotalSubStings;
}
#endif
#if 0
//
// Given a string s consisting only of characters a, b and c.
// Return the number of substrings containing at least one occurrence of all these characters a, b and c.
//
// Runtime: 12 ms         beats: 25.00%
// Memory Usage: 8.76 MB  beats: 12.50%
//
int numberOfSubstrings(char* s) {
  int Len;
  int Index;
  int SubStrings;
  int TotalSubStings;
  int Chars[3] = {0};

  //
  // Refere to the solution from
  // https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/solutions/516977/java-c-python-easy-and-concise/?envType=daily-question&envId=2025-03-11
  // The solution is better my original solution.
  //
  Len            = strlen (s);
  TotalSubStings = 0;
  SubStrings     = 0;
  for (Index = 0; Index < Len; Index++) {
    Chars[s[Index] - 'a']++;
    while (Chars[0] != 0 && Chars[1] != 0 && Chars[2] != 0) {
      Chars[s[SubStrings++] - 'a']--;
    }
    TotalSubStings += SubStrings;
  }
  return TotalSubStings;
}
#endif

#if 0
//
// Given a string s consisting only of characters a, b and c.
// Return the number of substrings containing at least one occurrence of all these characters a, b and c.
//
//  TLE....
//
int numberOfSubstrings(char* s) {
  int  Len;
  int  Index;
  int  CIndex;
  int  TotalSubStings;
  int  Chars[3] = {0};


  //
  // Solution is implemented by myself.
  //
  Len            = strlen (s);
  TotalSubStings = 0;
  CIndex         = 0;
  for (Index = 0; Index + 3 <= Len; ) {
//    printf ("Index is %d\n", Index);
    for (; CIndex < Len; CIndex++) {
      Chars[s[CIndex] - 'a']++;
//      printf ("CIndex is %d\n", CIndex);
      if (Chars[0] != 0 && Chars[1] != 0 && Chars[2] != 0) {
        while (Index + 3 <= Len && Chars[0] != 0 && Chars[1] != 0 && Chars[2] != 0) {
//          printf ("Before - Chars[0] is %d, Chars[1] is %d, Chars[2] is %d\n", Chars[0], Chars[1], Chars[2]);
          Chars[s[Index++] - 'a']--;
//          printf ("After  - Chars[0] is %d, Chars[1] is %d, Chars[2] is %d\n", Chars[0], Chars[1], Chars[2]);
          TotalSubStings += (Len - CIndex);
//          printf ("TotalSubStings is %d\n", TotalSubStings);
        }
        CIndex++;
        break;
      }
    }
  }
  return TotalSubStings;
}
#endif

int
main (
  void
  )
{
  int  Number;


  printf ("\n\n");
  Number = numberOfSubstrings ("abcabc");
  if (Number == 10) {
    printf ("The nubmer of Substrings \"abcabc \" is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of Substrings \"abcabc \" is %d and result is failed. The result should be 10.\n", Number);
  }
  Number = numberOfSubstrings ("aaacb");
  if (Number == 3) {
    printf ("The nubmer of Substrings \"aaacb \"is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of Substrings \"aaacb \" is %d and result is failed. The result should be 3.\n", Number);
  }
  Number = numberOfSubstrings ("abc");
  if (Number == 1) {
    printf ("The nubmer of Substrings \"abc \"is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of Substrings \"abc \" is %d and result is failed. The result should be 1.\n", Number);
  }

  return 0;
}
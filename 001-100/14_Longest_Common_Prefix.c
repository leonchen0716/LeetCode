#include <stdio.h>
#include <stdbool.h>

#if 0
char * longestCommonPrefix(char ** strs, int strsSize){
  int   Max;
  int   Index;
  int   Index2;
  char  *FirstStr;
//  char  *Result;

  if (strsSize == 0) {
    return NULL;
  }

  Max = strlen (*strs);
  FirstStr = *strs;
  for (Index = 1; Index < strsSize; Index++) {
     for (Index2 = 0; Index2 < Max; Index2++) {
       if (strs[Index][Index2] != FirstStr[Index2]) {
         Max = Index2;
         break;
       }
     }
     if (Max == 0) {
       break;
     }
  }
  FirstStr[Max] =0;
  return FirstStr;
  //
  // If not allocate memory and copy string, the spend time is 0ms.
  // If allocate memory and copy string, the spend time is 4ms
  //
//  Result = (char *) malloc (Max + 1);
//  memcpy (Result, FirstStr, Max);
//  Result[Max] =0;
//  return Result;

}
#endif

char * longestCommonPrefix(char ** strs, int strsSize){
  int   Max;
  int   Index;
  int   Index2;
  char  *FirstStr;
  int   FirstStrLen;
  bool  AllMatch;

  FirstStr    = strs[0];
  FirstStrLen = strlen (FirstStr);


  for (Max = 0; Max < FirstStrLen; Max++) {
    AllMatch = true;
    for (Index = 1; Index < strsSize; Index++) {
      if (FirstStr[Max] != strs[Index][Max]) {
        AllMatch = false;
        break;
      }
    }
    if (!AllMatch) {
      break;
    }
  }
  FirstStr[Max] = 0;
  return FirstStr;
}

main (
  void
  )
{
  char *strs1[] = {"flower","flow","flight"};
  char *strs2[] = {"dog","racecar","car"};

  printf ("The string is %s  \n", longestCommonPrefix (strs1, 3));
  printf ("The string is %s  \n", longestCommonPrefix (strs2, 3));
//  printf ("The string %s is %d\n", s2, romanToInt (s2));
//  printf ("The string %s is %d\n", s3, romanToInt (s3));
//  printf ("The string %s is %d\n", s4, romanToInt (s4));
//  printf ("The string %s is %d\n", s5, romanToInt (s5));
}
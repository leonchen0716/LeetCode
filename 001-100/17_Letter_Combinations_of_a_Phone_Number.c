#include <stdio.h>
//
// study the code to use backtracking method
// If possible, I would like not use recursion version to resolve this problem
//

void catRes(char **result, char **phone, char *digits, char *tmp, int nowIndex,
             int *resLen) {

    if (nowIndex == strlen(digits)) {
        tmp[nowIndex] = 0;
        result[(*resLen)] = (char *)malloc(strlen(tmp) + 1);
        strcpy(result[(*resLen)], tmp);
        (*resLen)++;
        return;

    }
    char *phoneData = phone[digits[nowIndex] - '0' - 2];
    for (int i = 0; i < strlen(phoneData); i++) {
        tmp[nowIndex] = phoneData[i];
        catRes(result, phone, digits, tmp, nowIndex + 1, resLen);
    }
}

char **letterCombinations2(char * digits, int* returnSize){
  char *phone[8] = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
  char **result = (char **)malloc(sizeof(char *) * 4000);
  char tmp[9];
  int resLen = 0;
  if (strlen(digits) == 0) {
      *returnSize = resLen;
      return result;
  }
  catRes(result, phone, digits, tmp, 0, &resLen);
  *returnSize = resLen;
  return result;
}

//
// solution to not use backtracking method.
// compare with backtracking method, it is very fast.
//
char **letterCombinations(char * digits, int* returnSize){
  char *Phone[8] = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
  char **Result;
  int  AllocateSize;
  int  DigitsLen;
  int  AssignCount;
  int  Index;
  int  IndexTimes;
  int  IndexCount;
  int  IndexChar;
  int  TotalIndex;
  char *PhoneData;
  int  Times;

  DigitsLen = strlen (digits);
  //
  // Handle the DigitsLen case
  //
  if (DigitsLen == 0) {
    *returnSize = 0;
    return NULL;
  }

  //
  // calculate memory size which to be allocated
  //
  AllocateSize = 1;
  for (Index = 0; Index < DigitsLen; Index++) {
     if (digits[Index] == '7' || digits[Index] == '9') {
       AllocateSize *= 4;
     } else {
       AllocateSize *= 3;
     }
  }
  //
  // Initialize memory and set the end of string is 0
  //
  Result = (char **)malloc(sizeof(char *) * AllocateSize);
  for (Index = 0; Index < AllocateSize; Index++) {
     Result[Index] = (char *)malloc (DigitsLen + 1);
     Result[Index][DigitsLen] = 0;
  }
  //
  // Set value by digitals character by character.
  //
  AssignCount = AllocateSize;
  for (Index = 0; Index < DigitsLen; Index++) {
    TotalIndex = 0;
    Times = AllocateSize / AssignCount;
    if (digits[Index] == '7' || digits[Index] == '9') {
      AssignCount /= 4;
    } else {
      AssignCount /= 3;
    }
    PhoneData = Phone[digits[Index] - '0' - 2];
    for (IndexTimes = 0; IndexTimes < Times; IndexTimes++) {
      for (IndexChar = 0; PhoneData[IndexChar] != 0; IndexChar++) {
        for (IndexCount = 0; IndexCount < AssignCount; IndexCount++) {
          Result[TotalIndex++][Index] = PhoneData[IndexChar];
        }
      }
    }
  }
  *returnSize = AllocateSize;
  return Result;

}

main (
  void
  )
{
//  char *Str = "23";
  char *Str = "976";
  int  ReturnSize;
  char **StringArray;
  int  Index;
  char *Str2 = "";


  StringArray = letterCombinations (Str, &ReturnSize);

  printf ("\nThe result is :\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("%s ", StringArray[Index]);
  }
  StringArray = letterCombinations (Str2, &ReturnSize);

  printf ("\nThe result is :\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("%s ", StringArray[Index]);
  }
//  StringArray = letterCombinations2 (Str, &ReturnSize);
//
//  printf ("\nThe result is :\n");
//  for (Index = 0; Index < ReturnSize; Index++) {
//    printf ("%s ", StringArray[Index]);
//  }


}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %lld\n", Row, matrix[Row]);
  }
  printf ("\n");
}

void
PrintintArray (int  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %d\n", Row, matrix[Row]);
  }
  printf ("\n");
}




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

void PrintFolders (char** folder, int folderSize) {
  int  Index;

  for (Index = 0; Index < folderSize; Index++) {
    printf ("  %s\n", folder[Index]);
  }

}

//
// Quick sort for dobule pointer example
//
int Cmp(const void *a, const void *b)
{
 char *A = *(char **)a;
 char *B = *(char **)b;

 while (*A == *B) {
   A++, B++;
 }
 return *A - *B;

}

bool
IsSubFolder (char *Folder, char *SubFolder) {
  int  Index;

  for (Index = 0; Folder[Index] != 0; Index++) {
    if (Folder[Index] != SubFolder[Index]) {
      return false;
    }
  }
  if (SubFolder[Index] != '/') {
    return false;
  }
  return true;
}

//
// Given a list of folders folder, return the folders after removing all sub-folders in those
// folders. You may return the answer in any order.
//
// If a folder[i] is located within another folder[j], it is called a sub-folder of it. A sub-folder
// of folder[j] must start with folder[j], followed by a "/". For example, "/a/b" is a sub-folder
// of "/a", but "/b" is not a sub-folder of "/a/b/c".
//
// The format of a path is one or more concatenated strings of the form: '/' followed by one or more
// lowercase English letters.
//
// For example, "/leetcode" and "/leetcode/problems" are valid paths while an empty string and "/" are not.
//
// Constraints:
//
// 1 <= folder.length <= 4 * 10^4
// 2 <= folder[i].length <= 100
// folder[i] contains only lowercase letters and '/'.
// folder[i] always starts with the character '/'.
// Each folder name is unique.
//
// Runtime 43    ms  Beats  66.67%
// Memory  25.65 MB  Beats  33.33%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** removeSubfolders(char** folder, int folderSize, int* returnSize) {
  int   Index;
  char  **Result;
  int   Left;
  int   Right;
  int   Cnt;

  qsort (folder, folderSize, sizeof (char*), Cmp);
  Result = malloc (folderSize * sizeof (char *));

  Left  = 0;
  Right = 1;
  Cnt   = 0;
  while (Left < folderSize) {
    Result[Cnt++] = folder[Left];
    Right = Left + 1;
    while (Right < folderSize && IsSubFolder (folder[Left], folder[Right])) {
      Right++;
    }
    Left = Right;
  }

  *returnSize = Cnt;
  return Result;
}

bool IsExpectedResult (char** ExpectedFolder, char** Folder, int Size) {
  int  Index;

  for (Index = 0; Index < Size; Index++) {
    if (strcmp (ExpectedFolder[Index], Folder[Index]) != 0) {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  char         *folder1[] = {"/a","/a/b","/c/d","/c/d/e","/c/f"};
  char         *folder2[] = {"/a","/a/b/c","/a/b/d"};
  char         *folder3[] = {"/a/b/c","/a/b/ca","/a/b/d"};
  char         *folder1Ret[] = {"/a","/c/d","/c/f"};
  char         *folder2Ret[] = {"/a"};
  char         *folder3Ret[] = {"/a/b/c","/a/b/ca","/a/b/d"};
  char         **Result;
  int          Ret;
  //
  // Example 1:
  //
  // Input: folder = ["/a","/a/b","/c/d","/c/d/e","/c/f"]
  // Output: ["/a","/c/d","/c/f"]
  // Explanation: Folders "/a/b" is a subfolder of "/a" and "/c/d/e" is inside of folder "/c/d" in our filesystem.
  // Example 2:
  //
  // Input: folder = ["/a","/a/b/c","/a/b/d"]
  // Output: ["/a"]
  // Explanation: Folders "/a/b/c" and "/a/b/d" will be removed because they are subfolders of "/a".
  // Example 3:
  //
  // Input: folder = ["/a/b/c","/a/b/ca","/a/b/d"]
  // Output: ["/a/b/c","/a/b/ca","/a/b/d"]
  //
  printf ("\n\n");

  Result = removeSubfolders (folder1, sizeof (folder1) / sizeof (char *), &Ret);
  if (Ret == sizeof (folder1Ret) / sizeof (char *) && IsExpectedResult (folder1Ret, Result, Ret)) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintFolders (Result, Ret);
  } else {
    printf ("The test reuslt is passed and the expected result is :\n");
    PrintFolders (folder1Ret, sizeof (folder1Ret) / sizeof (char *));
    printf ("But the result is :\n");
    PrintFolders (Result, Ret);
  }

  Result = removeSubfolders (folder2, sizeof (folder2) / sizeof (char *), &Ret);
  if (Ret == sizeof (folder2Ret) / sizeof (char *) && IsExpectedResult (folder2Ret, Result, Ret)) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintFolders (Result, Ret);
  } else {
    printf ("The test reuslt is passed and the expected result is :\n");
    PrintFolders (folder2Ret, sizeof (folder2Ret) / sizeof (char *));
    printf ("But the result is :\n");
    PrintFolders (Result, Ret);
  }

  Result = removeSubfolders (folder3, sizeof (folder3) / sizeof (char *), &Ret);
  if (Ret == sizeof (folder3Ret) / sizeof (char *) && IsExpectedResult (folder3Ret, Result, Ret)) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintFolders (Result, Ret);
  } else {
    printf ("The test reuslt is passed and the expected result is :\n");
    PrintFolders (folder3Ret, sizeof (folder3Ret) / sizeof (char *));
    printf ("But the result is :\n");
    PrintFolders (Result, Ret);
  }

}
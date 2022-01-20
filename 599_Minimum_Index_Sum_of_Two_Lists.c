
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  int  Index;
  char *Str;
} INFO;

int MyStrCmp (char *Src, char *Dst) {
  int Index;

  for (Index = 0; Src[Index] == Dst[Index]; Index++);
  return Src[Index] - Dst[Index];

}

int MyStrCmp2 (char *Src, char *Dst) {
  int Index;

  for (Index = 0; Src[Index] == Dst[Index] && Src[Index] != 0; Index++);
  return Src[Index] - Dst[Index];

}

int Cmp (const void *a, const void *b) {
  return MyStrCmp (((INFO*)a)->Str, ((INFO*)b)->Str);
}


void PrintMatrixInfo (INFO *Info, int matrixSize) {
  int Index;

  printf ("\n");
  for (Index = 0; Index < matrixSize; Index++) {
    printf ("(%d). %s\n",  Info[Index].Index, Info[Index].Str);
  }
  printf ("\n");
}
//
// Suppose Andy and Doris want to choose a restaurant for dinner, and they both have a list
// of favorite restaurants represented by strings.
//
// You need to help them find out their common interest with the least list index sum.
// If there is a choice tie between answers, output all of them with no order requirement.
// You could assume there always exists an answer.
//
// Runtime: 85 ms
// Memory Usage: 14.7 MB
//
char ** findRestaurant(char ** list1, int list1Size, char ** list2, int list2Size, int* returnSize){
  INFO  *Info1;
  INFO  *Info2;
  int   Index;
  char  **Ret;
  int   UsedSize;
  int   MinCount;
  int   Diff;
  int   Index1;
  int   Index2;

  Info1 = malloc (list1Size * sizeof (INFO));
  for (Index = 0; Index < list1Size; Index++) {
    Info1[Index].Index = Index;
    Info1[Index].Str = list1[Index];
  }
  Info2 = malloc (list2Size * sizeof (INFO));
  for (Index = 0; Index < list2Size; Index++) {
    Info2[Index].Index = Index;
    Info2[Index].Str = list2[Index];
  }
  Ret = malloc (list1Size * sizeof (char *));
  qsort (Info1, list1Size, sizeof (INFO), Cmp);
//  PrintMatrixInfo (Info1, list1Size);
  qsort (Info2, list2Size, sizeof (INFO), Cmp);
//  PrintMatrixInfo (Info2, list2Size);

  UsedSize = 0;
  MinCount = INT_MAX;
  Index1 = 0;
  Index2 = 0;
  while (Index1 < list1Size && Index2 < list2Size) {
//    printf ("Str1 Idnex %d is %s and Str2 %d is %s\n", Index1, Info1[Index1].Str, Index2, Info2[Index2].Str);
    Diff = MyStrCmp2 (Info1[Index1].Str, Info2[Index2].Str);
    if (Diff == 0) {
      if (Info1[Index1].Index + Info2[Index2].Index < MinCount) {
        MinCount = Info1[Index1].Index + Info2[Index2].Index;
        UsedSize = 1;
        Ret[0] = Info1[Index1].Str;
      } else if (Info1[Index1].Index + Info2[Index2].Index == MinCount) {
        Ret[UsedSize++] = Info1[Index1].Str;
      }
      Index1++;
      Index2++;
    } else {
      if (Diff > 0) {
        Index2++;
      } else {
        Index1++;
      }
    }

  }
  *returnSize = UsedSize;
  return Ret;
}

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

//
// Example 1:
//
// Input: list1 = ["Shogun","Tapioca Express","Burger King","KFC"], list2 = ["Piatti","The Grill at Torrey Pines","Hungry Hunter Steakhouse","Shogun"]
// Output: ["Shogun"]
// Explanation: The only restaurant they both like is "Shogun".
// Example 2:
//
// Input: list1 = ["Shogun","Tapioca Express","Burger King","KFC"], list2 = ["KFC","Shogun","Burger King"]
// Output: ["Shogun"]
//
// Explanation: The restaurant they both like and have the least index sum is "Shogun" with index sum 1 (0+1).
//
void
main (
  void
  )
{
   char *Strs11[4] = {"Shogun","Tapioca Express","Burger King","KFC"};
   char *Strs12[4] = {"Piatti","The Grill at Torrey Pines","Hungry Hunter Steakhouse","Shogun"};
   char *Strs21[4] = {"Shogun","Tapioca Express","Burger King","KFC"};
   char *Strs22[3] = {"KFC","Shogun","Burger King"};
   char *Strs31[5] = {"Shogun","Piatti","Tapioca Express","Burger King","KFC"};
   char *Strs32[4] = {"Piatti","The Grill at Torrey Pines","Hungry Hunter Steakhouse","Shogun"};
   int  ColSize;
   char **Ret;

   Ret = findRestaurant (Strs11, 4, Strs12, 4, &ColSize);
   PrintStringArray (Ret, ColSize);
   Ret = findRestaurant (Strs21, 4, Strs22, 3, &ColSize);
   PrintStringArray (Ret, ColSize);
   Ret = findRestaurant (Strs31, 5, Strs32, 4, &ColSize);
   PrintStringArray (Ret, ColSize);
//
//  Matrix1 = (int **)malloc (2 * sizeof (int *));
//  for (Index = 0; Index < 2; Index++) {
//    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
//    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
//  }
//
//  printf ("The maxCount is %d\n", maxCount (3, 3, Matrix1, 2, Cols1));
//
//  Matrix2 = (int **)malloc (12 * sizeof (int *));
//  for (Index = 0; Index < 12; Index++) {
//    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
//    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
//  }
//  printf ("The maxCount is %d\n", maxCount (3, 3, Matrix2, 12, Cols1));
//
//  printf ("The maxCount is %d\n", maxCount (3, 3, NULL, 0, NULL));
}

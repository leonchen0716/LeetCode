#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>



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

#if 0
typedef struct {
  int  Width;
  int  Hight;
} MY_DATA;

PrintMyData (MY_DATA *matrix, int matrixSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
   printf ("  %3d   %3d\n", matrix[Row].Width, matrix[Row].Hight);
  }
  printf ("\n");

}



void UpdateRecord (int *Record, int RecordSize, int Target) {
  int Left;
  int Right;
  int Mid;

  Left = 0;
  Right = RecordSize - 1;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(Record[Mid] < Target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  Record [Left] = Target;
}

int cmp(const void *a, const void *b)
{


 if (((MY_DATA *)a)->Width != ((MY_DATA *)b)->Width) {
   return ((MY_DATA *)a)->Width - ((MY_DATA *)b)->Width;
 }
 return ((MY_DATA *)b)->Hight - ((MY_DATA *)a)->Hight;
}


//
// You are given a 2D array of integers envelopes where envelopes[i] = [wi, hi] represents the width and the height of an envelope.
//
// One envelope can fit into another if and only if both the width and height of one envelope are greater than the other envelope's width and height.
//
// Return the maximum number of envelopes you can Russian doll (i.e., put one inside the other).
//
// Note: You cannot rotate an envelope.
//
// Runtime: 28 ms
// Memory Usage: 8.7 MB
//
int maxEnvelopes(int** envelopes, int envelopesSize, int* envelopesColSize){
  int        *Record;
  int        Count;
  int        Index;
  int        Row;
  MY_DATA    *MyData;

  //
  // You can solve this problem in this way :
  //
  // let's suppose the values are given as...
  // [2,3]
  // [4,6]
  // [3,7]
  // [4,8]
  //
  // If we Sort this envelopes in a tricky way that Sort the envelopes according to width BUT when the values of height are same, we can sort it in reverse way like this :
  //
  // [2,3]
  // [3,7]
  // [4,8]
  // [4,6]
  //
  // Now just Do LIS on the all height values, you will get the answer
  //

  MyData = (MY_DATA *)malloc (envelopesSize * sizeof (MY_DATA));
  for (Row = 0; Row < envelopesSize; Row++) {
    MyData[Row].Width = envelopes[Row][0];
    MyData[Row].Hight = envelopes[Row][1];
  }
  qsort(MyData, envelopesSize, sizeof(MY_DATA), cmp);

  Record = (int *)malloc (envelopesSize * sizeof (int));
  Record[0] = MyData[0].Hight;
  Count = 1;
  for (Index = 1; Index < envelopesSize; Index++) {
    if (MyData[Index].Hight > Record[Count - 1]) {
      Record[Count++] = MyData[Index].Hight;
    } else {
      UpdateRecord (Record, Count, MyData[Index].Hight);
    }
  }
  free (Record);
  free (MyData);
  return Count;
}
#endif

void UpdateRecord (int *Record, int RecordSize, int Target) {
  int Left;
  int Right;
  int Mid;

  Left = 0;
  Right = RecordSize - 1;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(Record[Mid] < Target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  Record [Left] = Target;
}

int cmp(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return A[0] - B[0];
 }
 return B[1] - A[1];
}
//
// You are given a 2D array of integers envelopes where envelopes[i] = [wi, hi] represents the width and the height of an envelope.
//
// One envelope can fit into another if and only if both the width and height of one envelope are greater than the other envelope's width and height.
//
// Return the maximum number of envelopes you can Russian doll (i.e., put one inside the other).
//
// Note: You cannot rotate an envelope.
//
// Runtime: 24 ms
// Memory Usage: 8.4 MB
//
int maxEnvelopes(int** envelopes, int envelopesSize, int* envelopesColSize){
  int        *Record;
  int        Count;
  int        Index;
  int        Row;

  //
  // You can solve this problem in this way :
  //
  // let's suppose the values are given as...
  // [2,3]
  // [4,6]
  // [3,7]
  // [4,8]
  //
  // If we Sort this envelopes in a tricky way that Sort the envelopes according to width BUT when the values of height are same, we can sort it in reverse way like this :
  //
  // [2,3]
  // [3,7]
  // [4,8]
  // [4,6]
  //
  // Now just Do LIS on the all height values, you will get the answer
  //
  //
  //
  qsort(envelopes, envelopesSize, sizeof(int *), cmp);

  Record = (int *)malloc (envelopesSize * sizeof (int));
  Record[0] = envelopes[0][1];
  Count = 1;
  for (Index = 1; Index < envelopesSize; Index++) {
    if (envelopes[Index][1] > Record[Count - 1]) {
      Record[Count++] = envelopes[Index][1];
    } else {
      UpdateRecord (Record, Count, envelopes[Index][1]);
    }
  }
  free (Record);
  return Count;
}

void
main (
  void
  )
{
  //
  // Input: envelopes = [[5,4],[6,4],[6,7],[2,3]]
  // Output: 3
  // Explanation: The maximum number of envelopes you can Russian doll is 3 ([2,3] => [5,4] => [6,7]).
  // Example 2:
  //
  // Input: envelopes = [[1,1],[1,1],[1,1]]
  // Output: 1
  //

  int Matrix1Temp[4][2] = {{5,4}, {6,4}, {6,7}, {2,3}};
  int **Matrix1;
  int Matrix2Temp[3][2] = {{1,1},{1,1},{1,1}};
  int **Matrix2;
  int Matrix3Temp[3][2] = {{1,1},{2,3},{1,1}};
  int **Matrix3;
  int Index;
  int ColSize;

  Matrix1 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  PrintTwoDimensionalArray (Matrix1, 4, 2);
  ColSize = 2;
  printf ("The max envelopes is %d\n", maxEnvelopes (Matrix1, 4, &ColSize));

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  PrintTwoDimensionalArray (Matrix2, 3, 2);
  ColSize = 2;
  printf ("The max envelopes is %d\n", maxEnvelopes (Matrix2, 3, &ColSize));

  Matrix3 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }
  PrintTwoDimensionalArray (Matrix3, 3, 2);
  ColSize = 2;
  printf ("The max envelopes is %d\n", maxEnvelopes (Matrix3, 3, &ColSize));
}


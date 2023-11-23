#include <stdio.h>
#include <stdbool.h>

#define SWAP(x,y) {int t; t = x; x = y; y = t;}

void rotate(int** matrix, int matrixSize, int* matrixColSize){
#if 0
  int  X;
  int  Y;
  int  NewX;
  int  NewY;
  int  Count;
  int  Row;
  int  Col;
  int  Temp;

  if (matrixSize <= 1) {
    return;
  }
  //
  //  1   2   3                7   2   1               7   4   1
  //
  //  4   5   6       -->      4   5   6　　 -->  　   8   5   2　　
  //
  //  7   8   9                9   8   3 　　　　   　 9   6   3
  //
  for (Row = 0; Row < matrixSize / 2; Row++) {
    for (Col = Row; Col < matrixSize - Row - 1; Col++) {
      X = Row;
      Y = Col;
      Temp = matrix[X][Y];
      for (Count = 0; Count < 3; Count++) {
        //
        // calculate counterclockwise address to put the data to original address.
        // Then it will be clockwise
        //
        NewX = matrixSize - Y - 1;
        NewY = X;
        matrix[X][Y] = matrix[NewX][NewY];
        X = NewX;
        Y = NewY;
      }
      matrix[X][Y] = Temp;
    }
  }
#endif
//
// Runtime
// Details
// 0ms
// Beats 100.00%of users with C
// Memory
// Details
// 6.86MB
// Beats 82.16%of users with C
//
  int  Row;
  int  Col;

  //
  //  1   2   3                7   8   9               7   4   1
  //
  //  4   5   6       -->      4   5   6　　 -->  　   8   5   2　　
  //
  //  7   8   9                1   2   3 　　　　   　 9   6   3
  //
  for (Row = 0; Row < matrixSize / 2; Row++) {
    for (Col = 0; Col < matrixSize; Col++) {
      SWAP (matrix[Row][Col], matrix[matrixSize - Row - 1][Col]);
    }
  }
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = Row + 1; Col < matrixSize; Col++) {
      SWAP (matrix[Row][Col], matrix[Col][Row]);
    }
  }
}

void
PrintMatrix (int **matrix, int matrixSize) {

  int Col;
  int Row;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");
}

void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1, 2, 3}, {4, 5, 6}, {7,8,9}};
  int **Matrix1;
  int Matrix2Temp[4][4] = {{5,1,9,11},{2,4,8,10},{13,3,6,7},{15,14,12,16}};
  int **Matrix2;
  int Index;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  printf ("Before rotate, the image is :\n");
  PrintMatrix (Matrix1, 3);
  rotate (Matrix1, 3, NULL);
  printf ("After rotate, the image is :\n");
  PrintMatrix (Matrix1, 3);

//  Matrix2 = (int **)malloc (4 * sizeof (int *));
//  for (Index = 0; Index < 4; Index++) {
//    Matrix2[Index] = (int *)malloc (4 * sizeof (int));
//    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 4);
//  }
//
//  printf ("Before rotate, the image is :\n");
//  PrintMatrix (Matrix2, 4);
//  rotate (Matrix2, 4, NULL);
//  printf ("After rotate, the image is :\n");
//  PrintMatrix (Matrix2, 4);
}
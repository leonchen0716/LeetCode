#include <stdio.h>
#include <stdbool.h>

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

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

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
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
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

  Matrix2 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix2[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 4);
  }

  printf ("Before rotate, the image is :\n");
  PrintMatrix (Matrix2, 4);
  rotate (Matrix2, 4, NULL);
  printf ("After rotate, the image is :\n");
  PrintMatrix (Matrix2, 4);
}
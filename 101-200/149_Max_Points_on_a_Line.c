#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


void
PrintArray (long double *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3f", matrix[Row]);
  }
  printf ("\n");
}

void
PrintRowCol (long double *matrix, int Row, int Col) {

  int Index;
  int Index2;

  printf ("\n");
  for (Index = 0; Index < Row; Index++) {
    printf ("\n");
    for (Index2 = 0; Index2 < Col; Index2++) {
      printf ("  %3f", matrix[Index * Col + Index2]);
    }
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
  if (*(long double *)a > *(long double *)b) {
    return 1;
  } else if  (*(long double *)a < *(long double *)b) {
    return -1;
  }
  return 0;
}
//
//
//int maxPoints(int** points, int pointsSize, int* pointsColSize){
//
//  long double *Record;
//  int         Index;
//  int         Index2;
//  long double X;
//  long double Y;
//  int         RecordCnt;
//  int         MaxCount;
//  int         Count;
//
//
//  if (pointsSize <= 2) {
//    return pointsSize;
//  }
//
//  Record = (long double*)malloc (sizeof(long double) * (pointsSize * (pointsSize - 1));
//  RecordCnt = 0;
//  for (Index = 0; Index < pointsSize; Index++) {
//    for (Index2 = Index + 1; Index2 < pointsSize; Index2++) {
//       X = (long double)points[Index][0] - (long double)points[Index2][0];
//       Y = (long double)points[Index][1] - (long double)points[Index2][1];
//       if (X == 0) {
//         Record[RecordCnt++] = INT_MAX;
//       } else {
//         Record[RecordCnt++] = Y / X;
//       }
//    }
//  }
//  printf ("The RecordCnt is %d\n", RecordCnt);
//  printf ("Before sorting.....\n");
//  PrintArray (Record, RecordCnt);
//  qsort(Record, RecordCnt, sizeof(long double), cmp);
//  printf ("After sorting.....\n");
//  PrintArray (Record, RecordCnt);
//  MaxCount = 1;
//  Count = 1;
//  for (Index = 1; Index < RecordCnt; Index++) {
//    if (Record[Index] != Record[Index - 1]) {
//      if (Count > MaxCount) {
//        MaxCount = Count;
//      }
//      Count = 1;
//    } else {
//      Count++;
//    }
//  }
//  if (Count > MaxCount) {
//    MaxCount = Count;
//  }
//  Count = pointsSize;
//  for (Index = pointsSize; Index >= 1; Index--) {
//    if ((Index * (Index - 1)) / 2 == MaxCount) {
//      Count = Index;
//      break;
//    }
//  }
//  return Count;
//}


//
//
// Given an array of points where points[i] = [xi, yi] represents a point on the
// X-Y plane, return the maximum number of points that lie on the same straight line.
//
// Input: points = [[1,1],[2,2],[3,3]]
// Output: 3
//
// Input: points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
// Output: 4
//
// Runtime: 9 ms
//
//
// TODO: Can improve to only use half memory and half time.
//       because 1 to 2 and 2 to 1 should be the same case.
//
int maxPoints(int** points, int pointsSize, int* pointsColSize){

  long double *Record;
  int         Index;
  int         Index2;
  long double X;
  long double Y;
  int         RecordCnt;
  int         MaxCount;
  int         Count;
  int         Offset;



  //
  //  A line is determined by two factors,say y=ax+b
  //  If two points(x1,y1) (x2,y2) are on the same line(Of course).
  //  Consider the gap between two points.
  //  We have (y2-y1)=a(x2-x1),a=(y2-y1)/(x2-x1) a is a rational, b is canceled since b is a constant
  //  If a third point (x3,y3) are on the same line. So we must have y3=ax3+b
  //  Thus,(y3-y1)/(x3-x1)=(y2-y1)/(x2-x1)=a
  //  Since a is a rational, there exists y0 and x0, y0/x0=(y3-y1)/(x3-x1)=(y2-y1)/(x2-x1)=a
  //  So we can use y0&x0 to track a line;
  //
  if (pointsSize <= 2) {
    return pointsSize;
  }

  //
  // Calculate slope to store in record (need skip itself because slope is calculated from two different pointers)
  // Record 0          to (pointsSize - 1)    is P0 <-> P1, P0 <-> P2, ...., P0 <-> Pn  (n = pointsSize - 1)
  // Record pointsSize to 2 *(pointsSize - 1) is P1 <-> P0, P1 <-> P2, ...., P1 <-> Pn  (n = pointsSize - 1)
  // ....
  //
  Record = (long double*)malloc (sizeof(long double) * pointsSize * (pointsSize - 1));
  RecordCnt = 0;
  for (Index = 0; Index < pointsSize; Index++) {
    for (Index2 = 0; Index2 < pointsSize; Index2++) {
      if (Index == Index2) {
        continue;
      }
      X = (long double)points[Index][0] - (long double)points[Index2][0];
      Y = (long double)points[Index][1] - (long double)points[Index2][1];
      if (X == 0) {
        Record[RecordCnt++] = INT_MAX;
      } else {
        Record[RecordCnt++] = Y / X;
      }
    }
  }
  //
  // Sort Record from low to high every  (pointsSize - 1) elements.
  // every block is pn <-> all of other pointers.
  //
//  PrintRowCol (Record, pointsSize, pointsSize - 1);
  for (Index = 0; Index < pointsSize; Index++) {
    qsort(Record + (pointsSize - 1) * Index, pointsSize - 1, sizeof(long double), cmp);
  }
//  PrintRowCol (Record, pointsSize, pointsSize - 1);

  //
  // Try to find the max smae value in all of blocks and the result is the answer.
  //
  MaxCount = 1;
  Count    = 1;
  for (Index = 0; Index < pointsSize; Index++) {
    Count = 1;
    Offset = Index * (pointsSize - 1);
    for (Index2 = 1; Index2 < pointsSize - 1; Index2++) {
      if (Record[Offset + Index2] != Record[Offset +  Index2 - 1]) {
        if (Count > MaxCount) {
          MaxCount = Count;
        }
        Count = 1;
      } else {
        Count++;
      }
    }
    if (Count > MaxCount) {
      MaxCount = Count;
    }
  }
  free (Record);
  return MaxCount + 1;
}

int
main (
  void
)
{
  int Matrix1Temp[3][2] = {{1,1}, {2,2}, {3,3}};
  int **Matrix1;
  int *Matrix1Col;
  int Index;
  int Matrix2Temp[6][2] = {{1,1}, {3,2}, {5,3},{4,1}, {2,3}, {1,4}};
  int **Matrix2;
  int *Matrix2Col;
  int Matrix3Temp[7][2] = {{0,0}, {4,5}, {7,8},{8,9}, {5,6}, {3,4}, {1,1}};
  int **Matrix3;
  int *Matrix3Col;


  Matrix1 = (int **)malloc (3 * sizeof (int *));
  Matrix1Col = (int *)malloc (3 * sizeof (int));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    Matrix1Col[Index] = 2;
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }

  printf ("The maxPoints is %d\n", maxPoints (Matrix1, 3, Matrix1Col));


  Matrix2 = (int **)malloc (6 * sizeof (int *));
  Matrix2Col = (int *)malloc (6 * sizeof (int));
  for (Index = 0; Index < 6; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    Matrix2Col[Index] = 2;
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }

  printf ("The maxPoints is %d\n", maxPoints (Matrix2, 6, Matrix2Col));


  Matrix3 = (int **)malloc (7 * sizeof (int *));
  Matrix3Col = (int *)malloc (7 * sizeof (int));
  for (Index = 0; Index < 7; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    Matrix3Col[Index] = 2;
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }

  printf ("The maxPoints is %d\n", maxPoints (Matrix3, 7, Matrix3Col));

  return 0;
}
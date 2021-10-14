#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {
//
//  int Row;
//  int Col;
//
//  printf ("The matrixSize is %d \n", matrixSize);
//  for (Row = 0; Row < matrixSize; Row++) {
//    printf ("(%03d). ", Row + 1);
//    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
//       printf ("  %3d", matrix [Row][Col]);
//    }
//    printf ("\n");
//  }
//  printf ("\n");
//
//}
//
///**
// * Return an array of arrays of size *returnSize.
// * The sizes of the arrays are returned as *returnColumnSizes array.
// * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
// */
//int** generate(int numRows, int* returnSize, int** returnColumnSizes){
//  int   **ReturnBuffer;
//  int   Index;
//  int   Row;
//  int   Col;
//  int   EndofCol;
//
//  *returnSize = numRows;
//  ReturnBuffer = (int **) malloc (numRows * sizeof (int *));
//  *returnColumnSizes =  (int *) malloc (numRows * sizeof (int));
//  for (Index = 0; Index < numRows; Index++) {
//    (*returnColumnSizes)[Index] = Index + 1;
//    ReturnBuffer[Index] = malloc ((Index + 1) * sizeof (int));
//  }
//  ReturnBuffer[0][0] = 1;
//  for (Row = 1; Row < numRows; Row++) {
//    ReturnBuffer[Row][0] = 1;
//    ReturnBuffer[Row][Row] = 1;
//    EndofCol = (Row + 1) % 2 == 0 ? (Row + 1) / 2 : (Row + 1) / 2 + 1;
//    for (Col = 1; Col <  EndofCol; Col++) {
//      ReturnBuffer[Row][Col] = ReturnBuffer[Row - 1][Col - 1] + ReturnBuffer[Row - 1][Col];
//      ReturnBuffer[Row][Row - Col] = ReturnBuffer[Row][Col];
//    }
//  }
//
//  return ReturnBuffer;
//
//}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
// If using previous solution to get row, it can use to use O(n) space.
// But for the performance consideration, it should be O (n^2) time.
// Is it possible to enhance the performance to O(n)?
// If so, this should be a math question.
//                 1
//               1   1
//             1   2   1
//           1   3   3   1
//         1   4   6   4   1
//
// How could we get the row 5 col 2 value 4 and row 5 col 3 value 6 ?
// Using row 5 col 1 value 1 multiply (5 - 1) / 1 is 4
//       row 5 col 2 value 4 multiply (5 - 2) / 2 is 6
// Now, we get the solution.
// Note the value will cause overflow, we should use long long to calculate the value
// while multiply the value....
//
//Input: rowIndex = 3
//Output: [1,3,3,1]
//
//Input: rowIndex = 0
//Output: [1]
//
//Input: rowIndex = 1
//Output: [1,1]
//


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* getRow(int rowIndex, int* returnSize){
  int         *Buffer;
  int         Index;
  int         EndOfIndex;


  *returnSize = rowIndex + 1;
  Buffer = (int *)malloc ((rowIndex + 1) * sizeof (int));
  Buffer[0] = 1;
  if (rowIndex == 0) {
    return Buffer;
  }
  Buffer[rowIndex] = 1;
  EndOfIndex = (rowIndex + 1) % 2 == 0 ? (rowIndex + 1) / 2 : (rowIndex + 1) / 2 + 1;
  for (Index = 1; Index < EndOfIndex; Index++) {
    Buffer[Index] = (int)((long long)((long long)Buffer[Index - 1] * (long long)(rowIndex - Index + 1)) / Index);
    Buffer[rowIndex - Index] =  Buffer[Index];
  }
  return Buffer;
}

int
main (
  void
  )
{
  int   ReturnSize;
  int   *ReturnBuffers;


  ReturnBuffers = getRow (1, &ReturnSize);
  PrintArray (ReturnBuffers, ReturnSize);

}
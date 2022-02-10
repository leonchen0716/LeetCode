#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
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
typedef struct {
  int List;
  int Index;
  int Value;
  int NextValue;
} INFO;

#define SWAP(x, y) \
    INFO *tmp = x;\
    x = y;\
    y = tmp;

typedef struct {
  INFO  **Heap;
  int   Size;
  int   Capacity;
} HEAP;

int CompareInfo (INFO *Data1, INFO *Data2) {

  if (Data1->Value != Data2->Value) {
    return Data1->Value - Data2->Value;
  }
  return Data1->NextValue - Data2->NextValue;
}

void AddHeap (HEAP* Heap, INFO *Num) {
  int Child;
  int Parent;

  if (Heap->Size == 0) {
    Heap->Heap[Heap->Size] = Num;
    Heap->Size++;
    return;
  }
  Child = Heap->Size;
  while (true) {
    Parent = (Child - 1) / 2;
    if (CompareInfo (Num, Heap->Heap[Parent]) < 0) {
      Heap->Heap[Child] = Heap->Heap[Parent];
      if (Child == 0) {
        break;
      }
    } else {
      break;
    }
    Child = Parent;
  }
  Heap->Heap[Child] = Num;
  Heap->Size++;
}

INFO * PopHeap (HEAP* Heap) {
  int Child;
  int Parent;
  INFO *Ret;

  Ret = Heap->Heap[0];

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return Ret;
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
  Heap->Heap[0] = Heap->Heap[Heap->Size - 1];
  Heap->Size--;

  Parent = 0;
  while (true) {
    Child = Parent * 2 + 1;
    if (Child < Heap->Size) {
      if (Child + 1 < Heap->Size) {
        if (CompareInfo (Heap->Heap[Child + 1], Heap->Heap[Child]) < 0)  {
          Child++;
        }
      }
      if (CompareInfo (Heap->Heap[Child], Heap->Heap[Parent]) < 0)  {
        SWAP (Heap->Heap[Child], Heap->Heap[Parent]);
      } else {
        break;
      }
    } else {
      break;
    }
    Parent = Child;
  }
  return Ret;
}

HEAP* CreateHeap (int Cap) {
  HEAP   *Heap;

  Heap            = calloc (1, sizeof (HEAP));
  Heap->Heap      = malloc (Cap *  sizeof (INFO *));
  Heap->Size      = 0;
  Heap->Capacity  = Cap;
  return Heap;
}

void FreeHeap (HEAP* Heap) {
  if (Heap->Heap != NULL) {
    free (Heap->Heap);
  }
  free (Heap);
}

void PrintDataInfo (INFO    *Info) {
  printf ("List is %d, Index is %d, Value is %d and NextValue is %d\n", Info->List, Info->Index, Info->Value, Info->NextValue);
}

//
// You have k lists of sorted integers in non-decreasing order. Find the smallest range that includes
// at least one number from each of the k lists.
//
// We define the range [a, b] is smaller than range [c, d] if b - a < d - c or a < c if b - a == d - c.
//
// Runtime: 86 ms
// Memory Usage: 8.8 MB
//
int* smallestRange(int** nums, int numsSize, int* numsColSize, int* returnSize){
  int    *ReturnBuffer;
  INFO   *DataInfoArray;
  INFO   *DataInfo;
  int    MaxValue;
  int    MinValue;
  int    Range;
  HEAP   *Heap;
  int    Index;
  bool   FoundMin;

  //
  // Using Min heap to implement this.
  //
  *returnSize = 2;
  ReturnBuffer = malloc (2 * sizeof (int));
  DataInfoArray = malloc (numsSize * sizeof (INFO));
  MaxValue = INT_MIN;
  for (Index = 0; Index < numsSize; Index++) {
    DataInfoArray[Index].List      = Index;
    DataInfoArray[Index].Index     = 0;
    DataInfoArray[Index].Value     = nums[Index][0];
    DataInfoArray[Index].NextValue = numsColSize[Index] > 1 ? nums[Index][1] : INT_MAX;
    if (MaxValue < nums[Index][0]) {
      MaxValue = nums[Index][0];
    }
  }
  Heap = CreateHeap (numsSize);
  for (Index = 0; Index < numsSize; Index++) {
    AddHeap (Heap, &DataInfoArray[Index]);
  }
  MinValue = Heap->Heap[0]->Value;
  Range = MaxValue - Heap->Heap[0]->Value;
  ReturnBuffer[0] = MinValue;
  ReturnBuffer[1] = MaxValue;
  FoundMin = false;
  while (Range != 0 && Heap->Size != 0) {
    DataInfo = PopHeap (Heap);
    if (DataInfo->Index < numsColSize[DataInfo->List] - 1) {
      DataInfo->Index++;
      DataInfo->Value     = nums[DataInfo->List][DataInfo->Index];
      DataInfo->NextValue = numsColSize[DataInfo->List] > DataInfo->Index + 1 ? nums[DataInfo->List][DataInfo->Index + 1] : INT_MAX;
      if (MaxValue < DataInfo->Value) {
        MaxValue = DataInfo->Value;
      }
      AddHeap (Heap, DataInfo);
      if (!FoundMin) {
        MinValue = Heap->Heap[0]->Value;
      }
    } else if (!FoundMin) {
      MinValue = DataInfo->Value;
      FoundMin = true;
    }
    if (Range > MaxValue - MinValue) {
      Range = MaxValue - MinValue;
      ReturnBuffer[0] = MinValue;
      ReturnBuffer[1] = MaxValue;
    }
  }
  FreeHeap (Heap);
  free (DataInfoArray);
  return ReturnBuffer;

}

//
// Example 1:
//
// Input: nums = [[4,10,15,24,26],[0,9,12,20],[5,18,22,30]]
// Output: [20,24]
// Explanation:
// List 1: [4, 10, 15, 24,26], 24 is in range [20,24].
// List 2: [0, 9, 12, 20], 20 is in range [20,24].
// List 3: [5, 18, 22, 30], 22 is in range [20,24].
// Example 2:
//
// Input: nums = [[1,2,3],[1,2,3],[1,2,3]]
// Output: [1,1]
//
void
main (
  void
  )
{
  int Matrix11[5] = {4,10,15,24,26};
  int Matrix12[4] = {0,9,12,20};
  int Matrix13[4] = {5,18,22,30};
  int Matrix1Col[3] = {5, 4, 4};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{1,2,3},{1,2,3},{1,2,3}};
  int **Matrix2;
  int Matrix2Col[3] = {3, 3, 3};
  int Index;
  int RetSize;
  int *ReturnBuffer;

  Matrix1 = malloc (3 * sizeof (int *));
  Matrix1[0] = malloc (5 * sizeof (int));
  memcpy (Matrix1[0], Matrix11, sizeof (int) * 5);
  Matrix1[1] = malloc (4 * sizeof (int));
  memcpy (Matrix1[1], Matrix12, sizeof (int) * 4);
  Matrix1[2] = malloc (4 * sizeof (int));
  memcpy (Matrix1[2], Matrix13, sizeof (int) * 4);
//  PrintDoulbePointer (Matrix1, 3, Matrix1Col);
  ReturnBuffer = smallestRange (Matrix1, 3, Matrix1Col, &RetSize);
  PrintArray (ReturnBuffer, RetSize);

  Matrix2 = malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }
//  PrintDoulbePointer (Matrix2, 3, Matrix2Col);
  ReturnBuffer = smallestRange (Matrix2, 3, Matrix2Col, &RetSize);
  PrintArray (ReturnBuffer, RetSize);
}


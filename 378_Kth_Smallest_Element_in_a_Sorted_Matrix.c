#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))



void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
//Runtime: 36 ms
//Memory Usage: 9.6 MB
//
int kthSmallest(int** matrix, int matrixSize, int* matrixColSize, int k){
  int  *Result;
  int  TotalSize;
  int  Row;
  int  Col;
  int  ReturnValue;

  //
  // Covert two dimensional array and sort the array to find the kth smallest result.
  // May be we can try to use heap sort and only only sort to find kth smallest value
  // it should be faster than current design.
  // Improve part: implement max heap or min heap depends on which direction is faster.
  //
  TotalSize = matrixSize *  matrixColSize[0];
  Result = (int *)malloc (TotalSize * sizeof (int));

  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      Result[Row * matrixColSize[0] + Col] = matrix[Row][Col];
    }
  }
  qsort (Result, TotalSize, sizeof (int), cmp);

  ReturnValue = Result[k -1];
  free (Result);
  return ReturnValue;
}
#endif
#if 0
#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;


typedef struct {
  int  *Heap;
  int  Size;
  int  Capacity;
} HEAP;

void AddHeap (HEAP    *Heap, int num) {
   int Child;
   int Parent;

   if (Heap->Size == 0) {
     Heap->Heap[Heap->Size] = num;
     Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (num < Heap->Heap[Parent]) {
       Heap->Heap[Child] = Heap->Heap[Parent];
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child] = num;
   Heap->Size++;
}


int DeleteHeap (HEAP    *Heap) {
  int Child;
  int Parent;
  int Ret;

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return Heap->Heap[0];
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
  Ret = Heap->Heap[0];
  Heap->Heap[0] = Heap->Heap[Heap->Size - 1];
  Heap->Size--;
  //
  // Handle Min heap case:
  // Move parenet to child if parent is larger than child.
  // Need do this again and again. Until the first item is smaller
  // than both of 2 children.
  //
  while (true) {
    Parent = 0;
    while (true) {
      Child = Parent * 2 + 1;
      if (Child < Heap->Size) {
        if (Child + 1 < Heap->Size) {
          if (Heap->Heap[Child + 1] <  Heap->Heap[Child]) {
            Child++;
          }
        }
        if (Heap->Heap[Child] < Heap->Heap[Parent]) {
          SWAP (Heap->Heap[Child], Heap->Heap[Parent]);
        } else {
          break;
        }
      } else {
        break;
      }
      Parent = Child;
    }
    if (Parent == 0) {
      break;
    }
  }
  return Ret;
}

//
//Runtime: 36 ms
//Memory Usage: 9.6 MB
//
int kthSmallest(int** matrix, int matrixSize, int* matrixColSize, int k){
  HEAP Heap;
  int  TotalSize;
  int  Row;
  int  Col;
  int  ReturnValue;
  int  Index;

  //
  // Time is the same even if using heap sort.
  //
  TotalSize     = matrixSize *  matrixColSize[0];
  Heap.Heap     = (int *)malloc (TotalSize * sizeof (int));
  Heap.Size     = 0;
  Heap.Capacity = TotalSize;

  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      AddHeap (&Heap, matrix[Row][Col]);
    }
  }
  for (Index = 0; Index < k; Index++) {
    ReturnValue = DeleteHeap (&Heap);
  }

  free (Heap.Heap);
  return ReturnValue;
}
#endif

//
// Runtime: 28 ms
// Memory Usage: 8.6 MB
// Solution from leetcode, binary search. it should be the better method.
//
int kthSmallest(int** matrix, int matrixSize, int *matrixColSize, int k) {
//It seems strange that I need ColSize for a n*n matrix...
    int small=matrix[0][0], big=matrix[matrixSize-1][matrixSize-1], mid, cnt, i, j;
    while(small<big) {
        mid=small+big>>1;
        cnt=0;
        j=matrixSize-1;
        for(i=0;i<matrixSize;i++) {
            while(j>=0&&matrix[i][j]>mid) --j;
            cnt+=j+1;
        }
        if(cnt<k) small=mid+1;
        else big=mid;
    }
    return big;
}
//
//Input: matrix = [[1,5,9],[10,11,13],[12,13,15]], k = 8
//Output: 13
//Explanation: The elements in the matrix are [1,5,9,10,11,12,13,13,15], and the 8th smallest number is 13
//Example 2:
//
//Input: matrix = [[-5]], k = 1
//Output: -5
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1,5,9}, {10,11,13}, {12,13,15}};
  int **Matrix1;
  int Matrix2Temp[1][1] = {{-5}};
  int **Matrix2;
  int Index;
  int Col;


  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  Col = 3;
  printf ("The kthSmallest is %d\n", kthSmallest (Matrix1, 3, &Col, 8));

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 1);
  }
  Col = 1;
  printf ("The kthSmallest is %d\n", kthSmallest (Matrix2, 1, &Col, 1));
}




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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define MAX_VALUE 10000

typedef struct MyListNode LIST_NODE;

struct MyListNode {
    int Start;
    int End;
    LIST_NODE *next;
};


typedef struct {
  int        FirstNode;
  LIST_NODE  ListNode[MAX_VALUE + 1];
  int        Record[MAX_VALUE + 1];
  int        **ReturnBuffer;
  int        *ReturnColSize;
  int        Size;
  int        AllocatedSize;
  bool       NeedUpdate;
} SummaryRanges;


SummaryRanges* summaryRangesCreate() {
   SummaryRanges   *Ranges;
   int             Index;

   Ranges = calloc (1, sizeof (SummaryRanges));
   Ranges->FirstNode = -1;
   Ranges->AllocatedSize = MAX_VALUE / 2 + 1;
   Ranges->ReturnBuffer = (int **)malloc (Ranges->AllocatedSize * sizeof (int *));
   Ranges->ReturnColSize = (int *)malloc (Ranges->AllocatedSize * sizeof (int));
   for (Index = 0; Index < Ranges->AllocatedSize; Index++) {
     Ranges->ReturnBuffer[Index] = (int *)malloc (2 * sizeof (int));
     Ranges->ReturnColSize[Index] = 2;
   }
   return Ranges;
}

void summaryRangesAddNum(SummaryRanges* obj, int val) {
  LIST_NODE        *Node;
  LIST_NODE        *Pre;
  int              Index;

  if (obj->Record[val] == 1) {
    return;
  }
  obj->Record[val] = 1;
  if ((val != MAX_VALUE && obj->Record[val + 1] == 1) && (val != 0 && obj->Record[val - 1] == 1)) {
    Node = &obj->ListNode[obj->FirstNode];
    Pre  = NULL;
    while (Node != NULL) {
      if (Node->Start > val) {
        Pre->next = Node->next;
        Pre->End = Node->End;
        Node->next = NULL;
        break;
      }
      Pre = Node;
      Node = Node->next;
    }
    obj->NeedUpdate = true;
  } else if (val != MAX_VALUE && obj->Record[val + 1] == 1) {
    Node = &obj->ListNode[obj->FirstNode];
    Index = 0;
    while (Node != NULL) {
      if (Node->Start > val) {
        Node->Start--;
        obj->ReturnBuffer[Index][0]--;;
        break;
      }
      Index++;
      Node = Node->next;
    }
  } else if (val != 0 && obj->Record[val - 1] == 1) {
    Node = &obj->ListNode[obj->FirstNode];
    Pre  = NULL;
    Index = 0;
    while (Node != NULL) {
      if (Node->Start > val) {
        break;
      }
      Index++;
      Pre = Node;
      Node = Node->next;
    }
    Pre->End++;
    obj->ReturnBuffer[Index - 1][1]++;;
  } else {
    if (obj->FirstNode == -1) {
      obj->FirstNode = val;
      obj->ListNode[val].Start = val;
      obj->ListNode[val].End   = val;
      obj->ListNode[val].next  = NULL;
    } else {
      if (obj->FirstNode > val) {
        obj->ListNode[val].Start = val;
        obj->ListNode[val].End   = val;
        obj->ListNode[val].next  = &obj->ListNode[obj->FirstNode];
        obj->FirstNode = val;
      } else {
        obj->ListNode[val].Start = val;
        obj->ListNode[val].End   = val;
        Node = &obj->ListNode[obj->FirstNode];
        Pre  = NULL;
        while (Node != NULL) {
          if (Node->Start > val) {
            Pre->next = &obj->ListNode[val];
            obj->ListNode[val].next = Node;
            break;
          }
          Pre = Node;
          Node = Node->next;
        }
        if (Node == NULL) {
          Pre->next = &obj->ListNode[val];
          obj->ListNode[val].next = Node;
        }
      }
    }
    obj->NeedUpdate = true;
  }

}

int** summaryRangesGetIntervals(SummaryRanges* obj, int* retSize, int** retColSize) {
  int              Size;
  LIST_NODE        *Node;

  if (obj->NeedUpdate && obj->FirstNode != -1) {
    Size = 0;
    Node = &obj->ListNode[obj->FirstNode];
    while (Node != NULL) {
      obj->ReturnBuffer[Size][0] = Node->Start;
      obj->ReturnBuffer[Size][1] = Node->End;
      Size++;
      Node = Node->next;
    }
    obj->Size = Size;
  }
  *retSize = obj->Size;
  *retColSize = obj->ReturnColSize;
  return obj->ReturnBuffer;
}

void summaryRangesFree(SummaryRanges* obj) {
  int  Index;

  for (Index = 0; Index < obj->AllocatedSize; Index++) {
    free (obj->ReturnBuffer[Index]);
  }
  free (obj->ReturnBuffer);
  free (obj);
}
//
// Runtime: 144 ms
// Memory Usage: 30.3 MB
//
// Idea and implementation flow.
// Try to use bucket sort and list to improve search and insert performanc.
// 1. Using bucket sort to record the value is weather added first.
// 2. Using another bucket sort to record the max, min value and list. This record
//    is related with first one record also we can use list to find what we are want to
//    insert to handle insert and merge case.
// 3. Handle the case of only change min or max value to needn't reparse array again.
// 4. Only covert list to array only when user call summaryRangesGetIntervals () and
//    the NeedUpdate flag is enabled.
//
/**
 * Your SummaryRanges struct will be instantiated and called as such:
 * SummaryRanges* obj = summaryRangesCreate();
 * summaryRangesAddNum(obj, val);

 * int** param_2 = summaryRangesGetIntervals(obj, retSize, retColSize);

 * summaryRangesFree(obj);
*/
//
// Input
// ["SummaryRanges", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals"]
// [[], [1], [], [3], [], [7], [], [2], [], [6], []]
// Output
// [null, null, [[1, 1]], null, [[1, 1], [3, 3]], null, [[1, 1], [3, 3], [7, 7]], null, [[1, 3], [7, 7]], null, [[1, 3], [6, 7]]]
//
// Explanation
// SummaryRanges summaryRanges = new SummaryRanges();
// summaryRanges.addNum(1);      // arr = [1]
// summaryRanges.getIntervals(); // return [[1, 1]]
// summaryRanges.addNum(3);      // arr = [1, 3]
// summaryRanges.getIntervals(); // return [[1, 1], [3, 3]]
// summaryRanges.addNum(7);      // arr = [1, 3, 7]
// summaryRanges.getIntervals(); // return [[1, 1], [3, 3], [7, 7]]
// summaryRanges.addNum(2);      // arr = [1, 2, 3, 7]
// summaryRanges.getIntervals(); // return [[1, 3], [7, 7]]
// summaryRanges.addNum(6);      // arr = [1, 2, 3, 6, 7]
// summaryRanges.getIntervals(); // return [[1, 3], [6, 7]]
//
void
main (
  void
  )
{
  SummaryRanges    *Ranges;
  int              ReturnSize;
  int              *ReturnColSize;
  int              **ReturnBuffer;

  Ranges = summaryRangesCreate ();
  summaryRangesAddNum (Ranges, 1);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 3);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 7);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 2);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 5);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 6);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 10);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 11);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 12);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);

  summaryRangesAddNum (Ranges, 19);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 18);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 17);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
  summaryRangesAddNum (Ranges, 18);
  ReturnBuffer = summaryRangesGetIntervals (Ranges, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);

}


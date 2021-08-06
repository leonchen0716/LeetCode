#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>




struct Node {
    int           val;
    int           numChildren;
    struct Node** children;
};


void
printfNode (
  struct Node* root
  )
{
   struct Node* node;
   int    Index;
   if (root == NULL) {
     return;
   }
   node = root;
   for (Index = 0; Index < node->numChildren; Index++) {
      printfNode (node->children[Index]);
   }
   printf ("  %d", node->val);
}

//
// ====================================================DFS solution Start====================================================
//
//void Helper (struct Node* node, int* returnSize, int** returnColumnSizes, int ***ReturnBuffer, int Deepth) {
//
//   int    Index;
//   int    *Temp;
//   int    ColSize;
//
//   if (node == NULL) {
//     return;
//   }
//
//   for (Index = 0; Index < node->numChildren; Index++) {
//      Helper (node->children[Index], returnSize, returnColumnSizes, ReturnBuffer, Deepth + 1);
//   }
//   if (Deepth + 1 > *returnSize) {
//     *returnSize = Deepth + 1;
//   }
//
//   (*ReturnBuffer)[Deepth][(*returnColumnSizes)[Deepth]] = node->val;
//   (*returnColumnSizes)[Deepth] = (*returnColumnSizes)[Deepth] + 1;
//}
//
//
////
//// TODO: Encounter memory overflow issue but I cannot find it so I allocate very large memory
//// for it. need debug it .
////
///**
// * Return an array of arrays of size *returnSize.
// * The sizes of the arrays are returned as *returnColumnSizes array.
// * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
// */
//int** levelOrder(struct Node* root, int* returnSize, int** returnColumnSizes) {
//
//    int **ReturnBuffer;
//    int Index;
//
//
//    *returnSize = 0;
//     ReturnBuffer = (int **)malloc (sizeof(int *) * 1000);
//    *returnColumnSizes = (int *)malloc (sizeof(int) * 1000);
//    for (Index = 0; Index < 1000; Index++) {
//      ReturnBuffer[Index] = (int *)malloc (sizeof(int) * 10000);;
//      (*returnColumnSizes)[Index] = 0;
//    }
//
//    Helper (root, returnSize, returnColumnSizes, &ReturnBuffer, 0);
//    return ReturnBuffer;
//}
//
// ====================================================DFS solution End====================================================
//
//
// ====================================================BFS solution Start====================================================
//
#define MAXCOL 10000

struct Node *Queue[MAXCOL] = {0};
int         Level[1000] = {0};

//
//
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** levelOrder(struct Node* root, int* returnSize, int** returnColumnSizes) {
  int **ReturnBuffer;
  int Items;
  int Records;
  int Index;
  int IndexChild;
  int ColSize;
  int StartIndex;

  if (root == NULL) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    return NULL;
  }
  Items = 0;
  Records = 0;
  Queue[Items++] = root;
  Level[Records] = Items;

  //
  // Put all of nodes to queue and record the same level nodes.
  //
  for (Index = 0; Index < Items; Index++) {
    for (IndexChild = 0; IndexChild < Queue[Index]->numChildren; IndexChild++) {
      if (Queue[Index]->children[IndexChild] != NULL) {
        Queue[Items++] = Queue[Index]->children[IndexChild];
      }
    }
    if (Level[Records] - 1 == Index) {
       Level[++Records] = Items;
    }
  }

  //
  // Allocate memory according to Queue and Level array and put the data to
  // return buffer.
  //
  *returnSize = Records;
  ReturnBuffer = (int **)malloc (sizeof(int *) * Records);
  *returnColumnSizes = malloc (sizeof(int) * Records);
  for (Index = 0; Index < Records; Index++) {
    if (Index == 0) {
      ColSize = Level[0];
      StartIndex = 0;
    } else {
      ColSize = Level[Index] - Level[Index - 1];
      StartIndex = Level[Index - 1];
    }
    ReturnBuffer[Index] = (int *)malloc (sizeof(int) * ColSize);
    for (IndexChild = 0; IndexChild < ColSize; IndexChild++) {
      ReturnBuffer[Index][IndexChild] = Queue[StartIndex + IndexChild]->val;
    }
    (*returnColumnSizes)[Index] = ColSize;
  }

  return ReturnBuffer;
}
//
// ====================================================BFS solution End====================================================
//

//
// ====================================================Sample BFS solution Start====================================================
//
//
// Copy from Leetocde, For this case, should use BFS (Bread First Search) not DFS
// (Deep First Search)for this case. We should do collect all of the same level
//   values and then goto next level.
//
///**
// * Return an array of arrays of size *returnSize.
// * The sizes of the arrays are returned as *returnColumnSizes array.
// * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
// */
//#define MAXCOL 5000
//#define MAXROW 1000
//struct Node *queue[MAXCOL] = {0};
//int** levelOrder(struct Node* root, int* returnSize, int** returnColumnSizes) {
//    *returnSize = 0;
//    if (root == NULL)
//    {
//        *returnColumnSizes = NULL;
//        return NULL;
//    }
//    *returnColumnSizes = malloc(MAXCOL*sizeof(int));
//    int **res = malloc(MAXROW*sizeof(int*));
//    int front = 0, rear = 0;
//    queue[rear++] = root;
//    while (front != rear)
//    {
//        int capacity = (rear + MAXCOL - front) % MAXCOL;  // 計算此層節點大小
//        res[returnSize[0]] = malloc(capacity*sizeof(int));
//        returnColumnSizes[0][returnSize[0]] = capacity;
//        for (int i=0; i<capacity; i++)
//        {
//            struct Node *node = queue[front];
//            front = (front + 1) % MAXCOL;
//            res[returnSize[0]][i] = node->val;
//            for (int j = 0; j < node->numChildren; j++) //將此層結點的children節點放入
//            {
//                if (node->children[j])
//                {
//                    queue[rear] = node->children[j];
//                    rear = (rear + 1) % MAXCOL;
//                }
//            }
//        }
//        returnSize[0]++;
//    }
//    return res;
//}
//
// ====================================================Sample BFS solution End====================================================
//
void
main (
  void
  )
{
  struct Node  Root;
  struct Node  node10;
  struct Node  node11;
  struct Node  node12;
  struct Node  node20;
  struct Node  node21;
  int          ReturnSize;
  int          *ReturnColumnSizes;
  int          Index;
  int          Index2;
  int          **ReturnBuffer;

// [1,null,3,2,4,null,5,6]
  Root.val         = 1;
  Root.numChildren = 3;
  Root.children    = (struct Node**)malloc (3 * sizeof (struct Node*));
  node10.val         = 3;
  node10.numChildren = 2;
  node10.children    = (struct Node**)malloc (2 * sizeof (struct Node*));
  node11.val         = 2;
  node11.numChildren = 0;
  node11.children    = NULL;
  node12.val         = 4;
  node12.numChildren = 0;
  node12.children    = NULL;
  Root.children[0] = &node10;
  Root.children[1] = &node11;
  Root.children[2] = &node12;
  node20.val         = 5;
  node20.numChildren = 0;
  node20.children    = NULL;
  node21.val         = 6;
  node21.numChildren = 0;
  node21.children    = NULL;
  node10.children[0] = &node20;
  node10.children[1] = &node21;
  printfNode (&Root);
  ReturnBuffer = levelOrder (&Root, &ReturnSize, &ReturnColumnSizes);

  printf ("\nThe return Size is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index2 = 0; Index2 < ReturnColumnSizes[Index]; Index2++) {
      printf ("  %d", ReturnBuffer[Index][Index2]);
    }
    printf ("\n");
  }

}
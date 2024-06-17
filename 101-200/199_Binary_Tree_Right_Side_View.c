#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

#if 0
#define SWAP_T(x, y) \
    struct TreeNode **tmp_t = x;\
    x = y;\
    y = tmp_t


//struct TreeNode   *mRecord1[100];
//struct TreeNode   *mRecord2[100];
//
// Given the root of a binary tree, imagine yourself standing on the right
// side of it, return the values of the nodes you can see ordered from top
// to bottom.
//
// Input: root = [1,2,3,null,5,null,4]
// Output: [1,3,4]
//
// Input: root = [1,null,3]
// Output: [1,3]
//
// Input: root = []
// Output: []
//
// Runtime: 4 ms
// Memory Usage: 6.6 MB
//
int* rightSideView(struct TreeNode* root, int* returnSize){
  int               *Buffer;
  struct TreeNode   **Queue1;
  struct TreeNode   **Queue2;
  int               Size1;
  int               Size2;
  int               Index;

  *returnSize = 0;
  if (root == NULL) {
    return NULL;
  }
  //
  // Spend time is 4 ms no matter dynamic allocating memory or using static array.
  // So keep using allocating memory version.
  //
//  Queue1 = mRecord1;
//  Queue2 = mRecord2;
  Queue1 = malloc (100 * sizeof (struct TreeNode *));
  Queue2 = malloc (100 * sizeof (struct TreeNode *));
  Buffer = malloc (100 * sizeof (int));
  Size1 = 0;
  Size2 = 0;
  Queue1[Size1++] = root;
  while (Size1 != 0) {
    for (Index = 0; Index < Size1; Index++) {
      if (Queue1[Index]->left != NULL) {
        Queue2[Size2++] = Queue1[Index]->left;
      }
      if (Queue1[Index]->right != NULL) {
        Queue2[Size2++] = Queue1[Index]->right;
      }
    }
    Buffer[(*returnSize)++] = Queue1[Size1 - 1]->val;
    SWAP_T (Queue1, Queue2);
    Size1 = Size2;
    Size2 = 0;
  }
  free (Queue1);
  free (Queue2);
  return Buffer;
}
#endif

int PreOrder (struct TreeNode* root, int *Buffer, int Depth) {
  int  LeftDepth;
  int  RightDepth;

  if (root == NULL) {
    return 0;
  }
  Buffer[Depth] = root->val;
  LeftDepth  = PreOrder (root->left,  Buffer, Depth + 1);
  RightDepth = PreOrder (root->right, Buffer, Depth + 1);

  return LeftDepth > RightDepth ? LeftDepth + 1 : RightDepth + 1;
}
//
// Given the root of a binary tree, imagine yourself standing on the right
// side of it, return the values of the nodes you can see ordered from top
// to bottom.
//
// Input: root = [1,2,3,null,5,null,4]
// Output: [1,3,4]
//
// Input: root = [1,null,3]
// Output: [1,3]
//
// Input: root = []
// Output: []
//
// Runtime: 0 ms
// Beats: 100.00%
// Memory: 6.20 MB
// Beats: 24.00%
//

int* rightSideView(struct TreeNode* root, int* returnSize) {
  //
  // Using pre-order tree traversal to do this.
  // the right sight value in every depth must be the last item can be found.
  // Therefore, we just need update the found value to Buffer[Depth] and the
  // Buffer[MaxDepth] is the answer.
  //
  int  *Buffer;
  int  Depth;

  Buffer = malloc (100 * sizeof (int));

  Depth = 0;
  *returnSize = PreOrder (root, Buffer, Depth);
  return Buffer;
}

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

/* Helper function that allocates a new node with the given key and
    NULL left and right pointers. */
struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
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

int
main (
  void
  )
{
  struct TreeNode   *Head;
  struct TreeNode   *Node;
  int               *Buffer;
  int               ReturSize;

  Head = newNode (1);
  Node = newNode (2);
  Head->left = Node;
  Node = newNode (3);
  Head->right = Node;
  Node = newNode (5);
  Head->left->right = Node;
  Node = newNode (4);
  Head->right->right = Node;

  Buffer = rightSideView (Head, &ReturSize);
  PrintArray (Buffer, ReturSize);

  Head = newNode (1);
  Node = newNode (3);
  Head->right = Node;

  Buffer = rightSideView (Head, &ReturSize);
  PrintArray (Buffer, ReturSize);

  Buffer = rightSideView (NULL, &ReturSize);
  PrintArray (Buffer, ReturSize);
}
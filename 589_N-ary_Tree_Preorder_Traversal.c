#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


struct Node {
    int val;
    int numChildren;
    struct Node** children;
};

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

/* Helper function that allocates a new node with the given key and
    NULL left and right pointers. */
struct Node* CreateNode(int val, int Count)
{
  struct Node* node;

  node = calloc(1, sizeof(struct Node));
  node->val            = val;
  node->numChildren    = Count;
  if (Count != 0) {
    node->children = calloc (Count, sizeof(struct Node *));
  }
  return node;
}

void Dfs (struct Node* root, int* UsedSize, int*Buffer) {
  int  Index;

  Buffer[(*UsedSize)++] = root->val;
  for (Index = 0; Index < root->numChildren; Index++) {
    Dfs(root->children[Index], UsedSize, Buffer);
  }
}

//
// Given the root of an n-ary tree, return the preorder traversal of its nodes' values.
//
// Nary-Tree input serialization is represented in their level order traversal. Each group
// of children is separated by the null value (See examples)
//
// Runtime: 12 ms
// Memory Usage: 8.3 MB
//
int* preorder(struct Node* root, int* returnSize) {
  int  *RetBuffer;

  *returnSize = 0;
  if (root == NULL) {
    return NULL;
  }
  RetBuffer = malloc (10000 * sizeof (int));
  Dfs (root, returnSize, RetBuffer);
  return RetBuffer;
}
//
// Example 1:
// Input: root = [1,null,3,2,4,null,5,6]
// Output: [1,3,5,6,2,4]
//
// Example 2:
// Input: root = [1,null,2,3,4,5,null,null,6,7,null,8,null,9,10,null,null,11,null,12,null,13,null,null,14]
// Output: [1,2,3,6,7,11,14,4,8,12,5,9,13,10]
//
void
main (
  void
  )
{
  struct Node  *Root;
  int          ReturnSize;
  int          *RetBuffer;

  Root =  CreateNode (1, 3);
  Root->children[0] = CreateNode (3, 2);
  Root->children[1] = CreateNode (2, 0);
  Root->children[2] = CreateNode (4, 0);
  Root->children[0]->children[0] = CreateNode (5, 0);
  Root->children[0]->children[1] = CreateNode (6, 0);

  RetBuffer = preorder (Root, &ReturnSize);
  PrintArray (RetBuffer, ReturnSize);

  Root =  CreateNode (1, 0);

  RetBuffer = preorder (Root, &ReturnSize);
  PrintArray (RetBuffer, ReturnSize);

  Root =  CreateNode (1, 4);
  Root->children[0] = CreateNode (2, 0);
  Root->children[1] = CreateNode (3, 2);
  Root->children[2] = CreateNode (4, 1);
  Root->children[3] = CreateNode (5, 2);
  Root->children[1]->children[0] = CreateNode (6, 0);
  Root->children[1]->children[1] = CreateNode (7, 1);
  Root->children[2]->children[0] = CreateNode (8, 1);
  Root->children[3]->children[0] = CreateNode (9, 1);
  Root->children[3]->children[1] = CreateNode (10, 0);
  Root->children[1]->children[1]->children[0] = CreateNode (11, 1);
  Root->children[2]->children[0]->children[0] = CreateNode (12, 0);
  Root->children[3]->children[0]->children[0] = CreateNode (13, 0);
  Root->children[1]->children[1]->children[0]->children[0] = CreateNode (14, 0);

  RetBuffer = preorder (Root, &ReturnSize);
  PrintArray (RetBuffer, ReturnSize);
}

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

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



void TreeHeler (struct TreeNode* root, int* returnSize, int* ProvidedSize, char ***ReturnBuffer, char *Record, int Index) {
  char   *Buffer;
  int    WriteBytes;

  if (root == NULL) {
    return;
  }
  if (root->left == NULL && root->right == NULL) {

    if (*returnSize + 1 > *ProvidedSize) {
      (*ProvidedSize) *= 2;
      *ReturnBuffer = realloc(*ReturnBuffer, sizeof(char *) * (*ProvidedSize));
    }

    WriteBytes = sprintf (&Record[Index], "%d", root->val);
    Record[Index + WriteBytes] = '\0';
    Buffer = (char *)malloc (strlen (Record) + 1);
    strcpy (Buffer, Record);
    (*ReturnBuffer)[(*returnSize)++] = Buffer;
    return;
  }
  WriteBytes = sprintf (&Record[Index], "%d->", root->val);
  TreeHeler (root->left, returnSize, ProvidedSize, ReturnBuffer, Record, Index + WriteBytes);
  TreeHeler (root->right, returnSize, ProvidedSize, ReturnBuffer, Record, Index + WriteBytes);
}
//
// Given the root of a binary tree, return all root-to-leaf paths in any order.
//
// A leaf is a node with no children.
//
// Input: root = [1,2,3,null,5]
// Output: ["1->2->5","1->3"]
//
// Input: root = [1]
// Output: ["1"]
//
// Runtime: 4 ms
// Memory Usage: 6.6 MB
//
char ** binaryTreePaths(struct TreeNode* root, int* returnSize){
  char  **ReturnBuffer;
  int   ProvidedSize;
  char  *Record;

  //
  // Using preorder to traversal the tree, and store the path to record if both left and righg child is NULL.
  // The max node count is 100 so reserve 600 bytes to store string.
  // Optimize part:
  // Using sprint to covert value to string and also can hande ->
  // To prevent from realloc too often, pre-alloce 16 items, re-allocate
  // to 32 items if the count is run out. if 32 is run out, re-allocate
  // to 64 .....
  //
  *returnSize = 0;
  ProvidedSize = 16;
  ReturnBuffer = (char **)malloc (ProvidedSize * sizeof (char *));
  Record = (char *)malloc (600);

  TreeHeler (root, returnSize, &ProvidedSize, &ReturnBuffer, Record, 0);

  free (Record);
  return ReturnBuffer;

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

int
main (
  void
  )
{
  struct TreeNode *Head;
  int    ReturnSize;
  char   **ReturnBuffer;

  Head = newNode (1);
  Head->left         = newNode (2);
  Head->right        = newNode (3);
  Head->left->left   = newNode (7);
  Head->left->right  = newNode (5);
  printf ("Start call binaryTreePaths....\n");
  ReturnBuffer = binaryTreePaths (Head, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  Head = newNode (1);
  printf ("Start call binaryTreePaths....\n");
  ReturnBuffer = binaryTreePaths (Head, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
}




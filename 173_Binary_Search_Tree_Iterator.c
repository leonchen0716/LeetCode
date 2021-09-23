#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_LEN  1024


struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};



typedef struct {
  int               Count;
  struct TreeNode   *Stack[MAX_LEN];
} BSTIterator;

void
PushNodesInLeftTreeToStack (
  BSTIterator      *obj,
  struct TreeNode  *Node
  )
{
  while (Node != NULL) {
    obj->Stack[obj->Count++] = Node;
    Node = Node->left;
  }

}
//
// Implement the BSTIterator class that represents an iterator over the in-order traversal
// of a binary search tree (BST):
//
// BSTIterator(TreeNode root) Initializes an object of the BSTIterator class. The root of
// the BST is given as part of the constructor. The pointer should be initialized to a non-
// existent number smaller than any element in the BST.
// boolean hasNext() Returns true if there exists a number in the traversal to the right of
// the pointer, otherwise returns false.
// int next() Moves the pointer to the right, then returns the number at the pointer.
// Notice that by initializing the pointer to a non-existent smallest number, the first
// call to next() will return the smallest element in the BST.
//
// You may assume that next() calls will always be valid. That is, there will be at least a
// next number in the in-order traversal when next() is called.
//
// Runtime: 40 ms
// Memory Usage: 17.3 MB
//
BSTIterator* bSTIteratorCreate(struct TreeNode* root) {
  BSTIterator  *obj;

  obj = (BSTIterator *)malloc (sizeof (BSTIterator));
  obj->Count = 0;
  PushNodesInLeftTreeToStack (obj, root);

  return obj;

}

int bSTIteratorNext(BSTIterator* obj) {
  struct TreeNode  *Node;

  Node = obj->Stack[--obj->Count];
  PushNodesInLeftTreeToStack (obj, obj->Stack[obj->Count]->right);
  return Node->val;
}

bool bSTIteratorHasNext(BSTIterator* obj) {
  return (bool) obj->Count;
}

void bSTIteratorFree(BSTIterator* obj) {
  free (obj);
}

struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}


struct TreeNode* insert(struct TreeNode* node, int val)
{

    /* 1.  Perform the normal BST insertion */
    if (node == NULL)
        return(newNode(val));

    if (val < node->val)
        node->left  = insert(node->left, val);
    else if (val > node->val)
        node->right = insert(node->right, val);
    else // Equal keys are not allowed in BST
        return node;

    return node;
}

void InOrder2(struct TreeNode *root, int Deepth) {
    if(root != NULL)
    {
        InOrder2(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder2(root->right,Deepth + 1);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder2 (root, 0);
  printf ("\n");
}

main (
  void
  )
{

  struct TreeNode  *root;
  BSTIterator      *obj;

  root = insert (NULL, 7);
  insert (root, 3);
  insert (root, 15);
  insert (root, 9);
  insert (root, 20);

  PrintInorder (root);
  obj = bSTIteratorCreate (root);
  printf ("The next node is %d\n", bSTIteratorNext (obj));
  printf ("The next node is %d\n", bSTIteratorNext (obj));
  printf ("Has next node %s\n",    bSTIteratorHasNext (obj) ? "True" : "False");
  printf ("The next node is %d\n", bSTIteratorNext (obj));
  printf ("Has next node %s\n",    bSTIteratorHasNext (obj) ? "True" : "False");
  printf ("The next node is %d\n", bSTIteratorNext (obj));
  printf ("Has next node %s\n",    bSTIteratorHasNext (obj) ? "True" : "False");
  printf ("The next node is %d\n", bSTIteratorNext (obj));
  printf ("Has next node %s\n",    bSTIteratorHasNext (obj) ? "True" : "False");
}



#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};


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


void preOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        printf("%d ", root->val);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void InOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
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

void PostOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        PostOrder(root->left);
        PostOrder(root->right);
        printf("%d ", root->val);
    }
}


bool isSameTree(struct TreeNode* p, struct TreeNode* q){
  if (p == NULL && q == NULL) {
    return true;
  }
  if ((p == NULL && q != NULL) || (p != NULL, q == NULL) || (q->val != p->val)) {
    return false;
  }

  if (!isSameTree (p->left, q->left)) {
    return false;
  }
  if (!isSameTree (p->right, q->right)) {
    return false;
  }
  return true;
}

int
main (
  void
  )
{
  struct TreeNode *Node;
  struct TreeNode *Node2;
  struct TreeNode *NewNode;

  Node = NULL;
  Node = insert (Node, 1);
  Node = insert (Node, 3);
  NewNode = newNode (2);
  Node->left = NewNode;

  Node2 = NULL;
  Node2 = insert (Node2, 1);
  Node2 = insert (Node2, 3);
//  Node2 = insert (Node2, 2);
  NewNode = newNode (2);
  Node2->left = NewNode;

  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;

  Node2 = NULL;
  Node2 = insert (Node2, 1);
  NewNode = newNode (2);
  Node2->right = NewNode;

  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (1);
  Node->right = NewNode;

  Node2 = NULL;
  Node2 = insert (Node2, 1);
  NewNode = newNode (2);
  Node2->right = NewNode;
  NewNode = newNode (1);
  Node2->left = NewNode;

  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");


}
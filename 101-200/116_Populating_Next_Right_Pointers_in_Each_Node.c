#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node     *left;
    struct Node     *right;
    struct Node     *next;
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
struct Node* newNode(int val)
{
    struct Node  * node = (struct Node*)
                        malloc(sizeof(struct Node));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    node->next   = NULL;
    return(node);
}


struct Node* insert(struct Node* node, int val)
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

void InOrder2(struct Node *root, int Deepth) {
    if(root != NULL)
    {
        InOrder2(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder2(root->right,Deepth + 1);
    }
}

void PrintInorder (struct Node *root) {
  printf ("\n");
  InOrder2 (root, 0);
  printf ("\n");
}

void PrintcorrectResult (struct Node *root) {
  struct Node *Node;

  while (root != NULL) {
    Node = root;
    printf ("\n");
    while (Node != NULL) {
      printf ("  %3d", Node->val);
      Node = Node->next;
    }
    root = root->left;
  }


}
#if 0
/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     struct Node *left;
 *     struct Node *right;
 *     struct Node *next;
 * };
 */
//
// You are given a perfect binary tree where all leaves are on the same level,
// and every parent has two children. The binary tree has the following definition:
//
// Populate each next pointer to point to its next right node. If there is no next right node, the next pointer should
// be set to NULL.
// Initially, all next pointers are set to NULL.
//
//
// Runtime 16 ms
// Beats 30.77% of users with C
// Memory 8.86 MB
// Beats 53.15% of users with C
//
struct Node* connect(struct Node* root) {
  struct Node     *Node;
  struct Node     *FirstNode;
  struct Node     *Left;
  struct Node     *Right;

  //
  // My initial idea is using recursion to handle this case. however, it restrict the
  // memory usage. I think we should not use DFS and change to use BFS for this case.
  //
  // Restriction:
  // 1. You may only use constant extra space.
  // 2. The recursive approach is fine. You may assume implicit stack space does
  //    not count as extra space for this problem.

  if (root == NULL) {
    return NULL;
  }
  Node = root;
  FirstNode = root;
  while (Node->left != NULL) {
    while (Node != NULL) {
      Left = Node->left;
      Right = Node->right;
      Left->next = Right;
      if (Node->next != NULL) {
        Right->next = Node->next->left;
      }
      Node = Node->next;
    }
    FirstNode = FirstNode->left;
    Node = FirstNode;
  }
  return root;
}
#endif

#if 0
/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     struct Node *left;
 *     struct Node *right;
 *     struct Node *next;
 * };
 */
//
// You are given a perfect binary tree where all leaves are on the same level,
// and every parent has two children. The binary tree has the following definition:
//
// Populate each next pointer to point to its next right node. If there is no next right node, the next pointer should
// be set to NULL.
// Initially, all next pointers are set to NULL.
//
// Runtime 13 ms
// Beats 51.75% of users with C
// Memory 8.85 MB
// Beats 53.15% of users with C
//
struct Node* connect(struct Node* root) {
  struct Node     *Node;
  struct Node     *FirstNode;

  if (root == NULL) {
    return NULL;
  }
  //
  // Not introduce Left and Right local variables to store the left and right nodes.
  // it indeed improves prerformance from 16 ms to 13 ms.
  // for the memory part. I assume the code very shot and not cosume extra memory not sure why
  // this code only beats 53.15%
  //
  Node = root;
  FirstNode = root;
  while (Node->left != NULL) {
    while (Node != NULL) {
      Node->left->next = Node->right;
      if (Node->next != NULL) {
        Node->right->next = Node->next->left;
      }
      Node = Node->next;
    }
    FirstNode = FirstNode->left;
    Node = FirstNode;
  }
  return root;
}
#endif

/**
 * Definition for a Node.
 * struct Node {
 *     int val;
 *     struct Node *left;
 *     struct Node *right;
 *     struct Node *next;
 * };
 */
//
// You are given a perfect binary tree where all leaves are on the same level,
// and every parent has two children. The binary tree has the following definition:
//
// Populate each next pointer to point to its next right node. If there is no next right node, the next pointer should
// be set to NULL.
// Initially, all next pointers are set to NULL.
//
//
// Runtime 8 ms
// Beats 89.51% of users with C
// Memory 9.19 MB
// Beats 11.19% of users with C
//
struct Node* connect(struct Node* root) {
  //
  // My initial idea is using recursion to handle this case. however, it restrict the
  // memory usage. I think we should not use DFS and change to use BFS for this case.
  //
  // Restriction:
  // 1. You may only use constant extra space.
  // 2. The recursive approach is fine. You may assume implicit stack space does
  //    not count as extra space for this problem.
  // Using recursion to resolve this problem. (must need use pre-order to set lower level next first).

  if (root == NULL || root->left == NULL) {
    return root;
  }
  root->left->next  = root->right;
  root->right->next = root->next ? root->next->left : NULL;
  connect (root->left);
  connect (root->right);
  return root;
}

int
main (
  void
  )
{
  struct Node *Node;
  struct Node *NewNode;

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (3);
  Node->right = NewNode;
  NewNode = newNode (4);
  Node->left->left = NewNode;
  NewNode = newNode (5);
  Node->left->right = NewNode;
  NewNode = newNode (6);
  Node->right->left = NewNode;
  NewNode = newNode (7);
  Node->right->right = NewNode;

  PrintInorder (Node);
  connect (Node);
  PrintcorrectResult (Node);


}
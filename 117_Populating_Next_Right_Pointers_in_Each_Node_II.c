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
    while (root->left == NULL && root->right == NULL && root->next != NULL) {
      root = root->next;
    }
    root = root->left != NULL ? root->left : root->right;
  }


}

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

struct Node* connect(struct Node* root) {
  struct Node     *Node;
  struct Node     *FirstNode;
  struct Node     *CurrentNode;

  //
  // My initial idea is using recursion to handle this case. however, it restrict the
  // memory usage. I think we should not use DFS and change to use BFS for this case.
  //
  // Restriction:
  // 1. You may only use constant extra space.
  // 2. The recursive approach is fine. You may assume implicit stack space does
  //    not count as extra space for this problem.
  //

  //
  // Ehance the first version to can handle all of the cases.
  //

  if (root == NULL) {
    return NULL;
  }

  Node = root;
  while (true) {
    CurrentNode = NULL;
    while (Node != NULL) {
      if (Node->left != NULL) {
        if (CurrentNode == NULL) {
          CurrentNode = Node->left;
          FirstNode = CurrentNode;
        } else {
          CurrentNode->next = Node->left;
          CurrentNode = Node->left;
        }
      }
      if (Node->right != NULL) {
        if (CurrentNode == NULL) {
          CurrentNode = Node->right;
          FirstNode = CurrentNode;
        } else {
          CurrentNode->next = Node->right;
          CurrentNode = Node->right;
        }
      }
      Node = Node->next;
    }
    if (CurrentNode == NULL) {
      break;
    }
    Node = FirstNode;
  }
  return root;
}

//
// Below code portion uses dummy to prevent from the CurrentNode == NULL check.
// It is an elegant method for this case.
//
//void connect(struct TreeLinkNode *root) {
//    if (!root) return;
//    struct TreeLinkNode *parent, *child, *leftMostParent = root, dummy = {0};
//    while (leftMostParent) {
//        parent = leftMostParent;
//        child = &dummy;
//        while (parent) {
//            if (parent->left) {
//                child->next = parent->left;
//                child = child->next;
//            }
//            if (parent->right) {
//                child->next = parent->right;
//                child = child->next;
//            }
//            parent = parent->next;
//        }
//        leftMostParent = dummy.next;
//        dummy.next = NULL;
//    }
//}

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

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (3);
  Node->right = NewNode;
  NewNode = newNode (5);
  Node->left->right = NewNode;
  NewNode = newNode (6);
  Node->left->right->left = NewNode;
  NewNode = newNode (7);
  Node->right->left = NewNode;
  NewNode = newNode (8);
  Node->right->left->right = NewNode;
  PrintInorder (Node);
  connect (Node);
  PrintcorrectResult (Node);

  Node = NULL;
  Node = insert (Node, 3);
  NewNode = newNode (9);
  Node->left = NewNode;
  NewNode = newNode (20);
  Node->right = NewNode;

  NewNode = newNode (15);
  Node->right->left = NewNode;
  NewNode = newNode (7);
  Node->right->right = NewNode;
  PrintInorder (Node);
  connect (Node);
  PrintcorrectResult (Node);
}
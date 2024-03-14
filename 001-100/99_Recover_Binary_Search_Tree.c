#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;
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

void InOrder(struct TreeNode *root) {
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder (root);
  printf ("\n");
}


#if 0
struct TreeNode *Pre;
struct TreeNode *First;
struct TreeNode *Second;

void UpdateSwapNode(struct TreeNode *Node)
{
  if(Node == NULL) {
    return;
  }
  UpdateSwapNode(Node->left);
  if (Pre != NULL && Pre->val > Node->val) {
    if (First == NULL) {
      First = Pre;
    }
    Second = Node;
  }
  Pre = Node;
  UpdateSwapNode(Node->right);

}

//
// You are given the root of a binary search tree (BST), where the values of exactly two nodes
// of the tree were swapped by mistake. Recover the tree without changing its structure.
//
// Follow up: A solution using O(n) space is pretty straight-forward. Could you devise a constant O(1)
//   space solution?
//
// Input: root = [3,1,4,null,null,2]
// Output: [2,1,4,null,null,3]
// Explanation: 2 cannot be in the right subtree of 3 because 2 < 3. Swapping 2 and 3 makes the BST valid.
//
//         3                 2
//     1       4     to   1      4
//           2                 3
//
// The first idea is converting Binary tree to array by inorder traversal and check which can be swapped.
//
// [3,1,4,null,null,2] to [1, 3, 2, 4].   And then can swap 2 and 3 to [1, 2, 3, 4]
// But we need array to store all of pointers. it violate The restriction.
//
// Coule we have a way to only store the two pointers which want to swap?
// <1> 3 -> 2 is descending so we remeber the 3 is the first one to be swap.
// <2> 2 is the last one descending so we remember the 2 is the second one to be swap.
//
//
// [8, 2, 7, 1, 3, 6, 9, NULL, NULL, NULL, NULL, NULL, NULL, 4]
//  to array is
// [1, 2, 3, 8, 6, 7, 4, 9]. need swap 4 and 8 to recover it to [1, 2, 3, 4, 6, 7, 8, 9]
//
// <1> 8 -> 6 is descending so we remeber the 8 is the first one to be swap.
// <2> 4 is the last one descending so we remember the 4 is the second one to be swap.
//
void recoverTree(struct TreeNode* root){
   Pre = NULL;
   First = NULL;
   Second = NULL;
   UpdateSwapNode (root);
   if (First != NULL && Second != NULL) {
     SWAP (First->val, Second->val);
   }
}
#endif
#define  PRE_NODE     0
#define  FIRST_NODE   1
#define  SECOND_NODE  2

void UpdateSwapNode(struct TreeNode *Node, struct TreeNode **Nodes)
{
  if(Node == NULL) {
    return;
  }
  UpdateSwapNode(Node->left, Nodes);
  if (Nodes[PRE_NODE] != NULL && Nodes[PRE_NODE]->val > Node->val) {
    if (Nodes[FIRST_NODE] == NULL) {
      Nodes[FIRST_NODE] = Nodes[PRE_NODE];
    }
    Nodes[SECOND_NODE] = Node;
  }
  Nodes[PRE_NODE] = Node;
  UpdateSwapNode(Node->right, Nodes);

}

//
// You are given the root of a binary search tree (BST), where the values of exactly two nodes
// of the tree were swapped by mistake. Recover the tree without changing its structure.
//
// Follow up: A solution using O(n) space is pretty straight-forward. Could you devise a constant O(1)
//   space solution?
//
// Input: root = [3,1,4,null,null,2]
// Output: [2,1,4,null,null,3]
// Explanation: 2 cannot be in the right subtree of 3 because 2 < 3. Swapping 2 and 3 makes the BST valid.
//
//         3                 2
//     1       4     to   1      4
//           2                 3
//
// The first idea is converting Binary tree to array by inorder traversal and check which can be swapped.
//
// [3,1,4,null,null,2] to [1, 3, 2, 4].   And then can swap 2 and 3 to [1, 2, 3, 4]
// But we need array to store all of pointers. it violate The restriction.
//
// Coule we have a way to only store the two pointers which want to swap?
// <1> 3 -> 2 is descending so we remeber the 3 is the first one to be swap.
// <2> 2 is the last one descending so we remember the 2 is the second one to be swap.
//
//
// [8, 2, 7, 1, 3, 6, 9, NULL, NULL, NULL, NULL, NULL, NULL, 4]
//  to array is
// [1, 2, 3, 8, 6, 7, 4, 9]. need swap 4 and 8 to recover it to [1, 2, 3, 4, 6, 7, 8, 9]
//
// <1> 8 -> 6 is descending so we remeber the 8 is the first one to be swap.
// <2> 4 is the last one descending so we remember the 4 is the second one to be swap.
//
// Runtime 10 ms
// Beats 85.61% of users with C
// Memory 10.02 MB
// Beats 71.97% of users with C
//
void recoverTree(struct TreeNode* root){
   struct TreeNode *Nodes[3] = {0};

   //
   // Using module variables is not a good practice so introduce an array TreeNode pointer
   // to store these information and passing these information through second parameter in
   // UpdateSwapNode ().
   //
   UpdateSwapNode (root, Nodes);
   if (Nodes[FIRST_NODE] != NULL && Nodes[SECOND_NODE] != NULL) {
     SWAP (Nodes[FIRST_NODE]->val, Nodes[SECOND_NODE]->val);
   }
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
  NewNode = newNode (3);
  Node->left = NewNode;
  NewNode = newNode (2);
  Node->left->right = NewNode;
  PrintInorder (Node);

  recoverTree (Node);
  PrintInorder (Node);

  Node = NULL;
  Node = insert (Node, 3);
  NewNode = newNode (1);
  Node->left = NewNode;
  NewNode = newNode (4);
  Node->right = NewNode;
  NewNode = newNode (2);
  Node->right->left = NewNode;

  PrintInorder (Node);

  recoverTree (Node);
  PrintInorder (Node);
//  Node = NULL;
//  Node = insert (Node, 1);
//  NewNode = newNode (2);
//  Node->left = NewNode;
//
//  Node2 = NULL;
//  Node2 = insert (Node2, 1);
//  NewNode = newNode (2);
//  Node2->right = NewNode;
//
//  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");
//
//  Node = NULL;
//  Node = insert (Node, 1);
//  NewNode = newNode (2);
//  Node->left = NewNode;
//  NewNode = newNode (1);
//  Node->right = NewNode;
//
//  Node2 = NULL;
//  Node2 = insert (Node2, 1);
//  NewNode = newNode (2);
//  Node2->right = NewNode;
//  NewNode = newNode (1);
//  Node2->left = NewNode;
//
//  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");


}
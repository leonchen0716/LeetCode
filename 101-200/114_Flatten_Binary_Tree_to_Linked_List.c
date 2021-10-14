#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct ListNode {
    int val;
    struct ListNode *next;
};


void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}

PrintList (struct ListNode* Head) {
  struct ListNode  *Node;

  printf ("\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n");
}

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

void InOrder(struct TreeNode *root, int Deepth) {
    if(root != NULL)
    {
        InOrder(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder(root->right,Deepth + 1);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder (root, 0);
  printf ("\n");
}

//
// Given an integer array nums where the elements are sorted in ascending order, convert it to a
// height-balanced binary search tree.
//
// A height-balanced binary tree is a binary tree in which the depth of the two subtrees of every
// node never differs by more than one.
//
// Input: nums = [-10,-3,0,5,9]
// Output: [0,-3,9,-10,null,5]
// Explanation: [0,-10,5,null,-3,null,9] is also accepted:
//
struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
  int       Mid;
  struct    TreeNode  *Node;

  if (numsSize <= 0 || nums == NULL) {
    return NULL;
  }
  Mid = numsSize / 2;
  Node = (struct TreeNode*) malloc(sizeof(struct TreeNode));
  Node->val = nums[Mid];
  Node->left = sortedArrayToBST (nums, Mid);
  Node->right = sortedArrayToBST (nums + Mid + 1, numsSize - Mid - 1);
  return Node;
}

struct TreeNode* sortedListToBST(struct ListNode* head){
  int                Count;
  struct ListNode    *LNode;
  struct TreeNode    *TNode;
  int                *Array;

  if (head == NULL) {
    return NULL;
  }
  LNode = head;
  for (Count = 0; LNode != NULL; LNode = LNode->next) {
    Count++;
  }
  Array = (int *)malloc (Count * sizeof(int));
  LNode = head;
  for (Count = 0; LNode != NULL; LNode = LNode->next) {
    Array[Count++] = LNode->val;
  }

  TNode = sortedArrayToBST (Array, Count);
  free (Array);
  return TNode;
}

int isBalancedHelper (struct TreeNode* Node, bool *Balanced) {
  int LDeepth;
  int RDeepth;

  if (Node == NULL || !(*Balanced)) {
    return 0;
  }
  LDeepth = isBalancedHelper(Node->left, Balanced) + 1;
  //
  // Add these two checks can reduce time from 25 ms to 9 ms
  //
  if (!(*Balanced)) {
    return 0;
  }
  RDeepth = isBalancedHelper(Node->right, Balanced) + 1;
  //
  // Add these two checks can reduce time from 25 ms to 9 ms
  //
  if (!(*Balanced)) {
    return 0;
  }
  if (abs (LDeepth - RDeepth) > 1) {
    *Balanced = false;
    return 0;
  }

  return LDeepth > RDeepth ? LDeepth : RDeepth;

}
//
// Given a binary tree, determine if it is height-balanced.
//
// For this problem, a height-balanced binary tree is defined as:
//
// a binary tree in which the left and right subtrees of every node differ in height
// by no more than 1.
//
bool isBalanced(struct TreeNode* root){
  bool  Balanced;
  if (root == NULL) {
    return true;
  }
  Balanced = true;
  isBalancedHelper (root, &Balanced);
  return Balanced;
}

//
//  Given a binary tree, find its minimum depth.
//
//  The minimum depth is the number of nodes along the shortest path from the root node down
//  to the nearest leaf node.
//
//  Note: A leaf is a node with no children.
//
int minDepth(struct TreeNode* root){
  int  LDeepth;
  int  RDeepth;
  if (root == NULL) {
    return 0;
  }
  if (root->left == NULL && root->right == NULL) {
    return 1;
  }
  LDeepth = minDepth (root->left);
  RDeepth = minDepth (root->right);

  if (LDeepth == 0) {
    return RDeepth + 1;
  } else if (RDeepth == 0) {
    return LDeepth + 1;
  } else {
    return RDeepth < LDeepth ? RDeepth + 1 : LDeepth + 1;
  }
}
//
//Given the root of a binary tree and an integer targetSum, return true if the tree
//has a root-to-leaf path such that adding up all the values along the path
//equals targetSum.
//
//A leaf is a node with no children.
//
//Input: root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22
//Output: true
//
bool hasPathSum(struct TreeNode* root, int targetSum){
  if (root == NULL) {
    return 0;
  }
  if (root->right == NULL && root->left == NULL) {
    if (targetSum - root->val == 0) {
      return true;
    }
    return false;
  }
  return hasPathSum (root->left, targetSum - root->val) || hasPathSum (root->right, targetSum - root->val);
}
//
// Given the root of a binary tree, flatten the tree into a "linked list":
//
// The "linked list" should use the same TreeNode class where the right child pointer
// points to the next node in the list and the left child pointer is always null.
// The "linked list" should be in the same order as a pre-order traversal of the binary tree.
//
void flatten(struct TreeNode* root){
//  struct TreeNode  *LChild;
  struct TreeNode  *RChild;

  if (root == NULL) {
    return;
  }

  flatten (root->left);
  flatten (root->right);


  RChild = root->right;
  root->right = root->left;
  root->left = NULL;
  while (root->right != NULL) {
    root = root->right;
  }
  root->right = RChild;

  return;
}

int
main (
  void
  )
{
  struct TreeNode *Head;
  struct TreeNode *NewNode;



//Input: root = [3,9,20,null,null,15,7]
//Output: true
//
//Input: root = [1,2,2,3,3,null,null,4,4]
//Output: false


  Head = newNode (1);
  NewNode = newNode (2);
  Head->left = NewNode;
  NewNode = newNode (5);
  Head->right = NewNode;
  NewNode = newNode (3);
  Head->left->left = NewNode;
  NewNode = newNode (4);
  Head->left->right = NewNode;
  NewNode = newNode (6);
  Head->right->right = NewNode;

  PrintInorder (Head);
  flatten (Head);
  PrintInorder (Head);

//  Head = newNode (1);
//  NewNode = newNode (2);
//  Head->left = NewNode;
//  NewNode = newNode (2);
//  Head->right = NewNode;
//  NewNode = newNode (3);
//  Head->left->left = NewNode;
//  NewNode = newNode (3);
//  Head->left->right = NewNode;
//  NewNode = newNode (4);
//  Head->left->left->left = NewNode;
//  NewNode = newNode (4);
//  Head->left->left->right = NewNode;
//
//  PrintInorder (Head);
//  printf ("has path sume ? %s\n", hasPathSum (Head, 11) ? "True" : "False");
//
//  Head = newNode (2);
//  NewNode = newNode (3);
//  Head->right = NewNode;
//  NewNode = newNode (4);
//  Head->right->right = NewNode;
//  NewNode = newNode (5);
//  Head->right->right->right = NewNode;
//  NewNode = newNode (6);
//  Head->right->right->right->right = NewNode;
//
//  PrintInorder (Head);
//  printf ("has path sume ? %s\n", hasPathSum (Head, 11) ? "True" : "False");

}
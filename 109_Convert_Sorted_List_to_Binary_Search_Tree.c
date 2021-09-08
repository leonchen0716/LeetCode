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
  printf ("The Count to be allocated is %d\n", Count);
  Array = (int *)malloc (Count * sizeof(int));
  LNode = head;
  for (Count = 0; LNode != NULL; LNode = LNode->next) {
    Array[Count++] = LNode->val;
  }

  TNode = sortedArrayToBST (Array, Count);
  free (Array);
  return TNode;
}

int
main (
  void
  )
{
  struct TreeNode *Node;
  struct ListNode Head1 = {-10};
  struct ListNode Node11 = {-3};
  struct ListNode Node12 = {0};
  struct ListNode Node13 = {5};
  struct ListNode Node14 = {9};

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  InsertNode (&Head1, &Node14);

  PrintList (&Head1);
  Node = sortedListToBST (&Head1);
  PrintInorder (Node);

}
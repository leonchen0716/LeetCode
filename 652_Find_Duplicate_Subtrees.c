#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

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


void PrintAllTree (struct TreeNode **Tree, int Size) {
  int  Index;

  printf ("\nTotal duplicated tree number is %d\n", Size);
  for (Index = 0; Index < Size; Index++) {
    printf ("Tree %d is:\n", Index + 1);
    PrintInorder (Tree[Index]);
  }

}

typedef struct {
  char            *Str;
  int             Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (char *Str) {
    HASH_DATA     *Data;
    HASH_FIND_STR (t, Str, Data);
    return Data;
}


void AddValue (char *Str) {
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));

     Data->Str   = Str;
     Data->Count = 1;
     HASH_ADD_STR(t, Str, Data);
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}


int GetNodesNum (struct TreeNode* Root) {
  if (Root == NULL) {
    return 1;
  }
  return GetNodesNum (Root->left) + GetNodesNum (Root->right) + 1;
}

int               mMaxSize;
char              **mSerialization;
int               mIndex;
struct TreeNode   **mRet;
int               mRetSize;

char *PostOrderProcess (struct TreeNode* Root) {
  char          *RetStr;
  char          *Left;
  char          *Right;
  HASH_DATA     *Data;

  if (Root == NULL) {
		RetStr = malloc (2 * sizeof(char));
		sprintf(RetStr, "#");
		mSerialization[mIndex++] = RetStr;
		return RetStr;
  }
  Left  = PostOrderProcess (Root->left);
  Right = PostOrderProcess (Root->right);
  RetStr = malloc (mMaxSize);
  sprintf(RetStr, "%d-%s-%s", Root->val, Left, Right);
  mSerialization[mIndex++] = RetStr;
  Data = FindValue (RetStr);
  if (Data != NULL) {
    if (Data->Count == 1) {
      mRetSize += 1;
      mRet = realloc (mRet, mRetSize * sizeof (struct TreeNode *));
      mRet[mRetSize - 1] = Root;
    }
    Data->Count++;
  } else {
    AddValue (RetStr);
  }

  return RetStr;
}

//
// Given the root of a binary tree, return all duplicate subtrees.
//
// For each kind of duplicate subtrees, you only need to return the root node of any one of them.
//
// Two trees are duplicate if they have the same structure with the same node values.
//
// Runtime: 162 ms
// Memory Usage: 196.6 MB
//
struct TreeNode** findDuplicateSubtrees(struct TreeNode* root, int* returnSize){
  int               NodesNum;
  int               Index;

  //
  // Can improve to not store whole string and only store hash value to
  // improve performance. If have time, can rewrite this again.
  //
  NodesNum      = GetNodesNum (root);
  mMaxSize      = 6 * NodesNum + 1;
  mSerialization = malloc (NodesNum * sizeof (char *));
  mRet = malloc (sizeof (struct TreeNode *));
  mIndex = 0;
  mRetSize = 0;
  PostOrderProcess (root);
  *returnSize = mRetSize;
  t = NULL;
  for (Index = 0; Index < NodesNum; Index++) {
    free (mSerialization[Index]);
  }
  FreeHash ();
  free (mSerialization);
  return mRet;
}
//
// Example 1:
// Input: root = [1,2,3,4,null,2,4,null,null,4]
// Output: [[2,4],[4]]
//
// Example 2:
// Input: root = [2,1,1]
// Output: [[1]]
//
// Example 3:
// Input: root = [2,2,2,3,null,3,null]
// Output: [[2,3],[3]]
//
void
main (
  void
  )
{
  struct TreeNode   *Root;
  int               Size;
  struct TreeNode   **Tree;

  Root = newNode (1);
  Root->left  = newNode (2);
  Root->right = newNode (3);
  Root->left->left  = newNode (4);

  Root->right->left  = newNode (2);
  Root->right->right = newNode (4);
  Root->right->left->left = newNode (4);

  Tree = findDuplicateSubtrees (Root, &Size);
  PrintAllTree (Tree, Size);


  Root = newNode (2);
  Root->left  = newNode (1);
  Root->right = newNode (1);
  Tree = findDuplicateSubtrees (Root, &Size);
  PrintAllTree (Tree, Size);

  Root = newNode (2);
  Root->left  = newNode (2);
  Root->right = newNode (2);
  Root->left->left  = newNode (3);
  Root->right->left = newNode (3);
  Tree = findDuplicateSubtrees (Root, &Size);
  PrintAllTree (Tree, Size);

}


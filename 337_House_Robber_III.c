#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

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

//
// TLE
//
//int order(struct TreeNode* root,int flag){
//    if(root==NULL){
//        return 0;
//    }
//    int temp1=0;
//    int temp2=0;
//    temp1=order(root->left,0)+order(root->right,0);
//    if(flag==0){
//        temp2=root->val+order(root->left,1)+order(root->right,1);
//    }
//    return temp1>temp2? temp1:temp2;
//}
//int rob(struct TreeNode* root) {
//    if(root==NULL){return 0;}
//    int temp1=0;
//    int temp2=0;
//    temp1=root->val+order(root->left,1)+order(root->right,1);
//    temp2=order(root->left,0)+order(root->right,0);
//    return temp1>temp2? temp1:temp2;
//}

//
// TLE
//
//int rob(struct TreeNode *root) {
//    if (root == NULL) return 0;
//
//    int val = 0;
//    int Total;
//    if (root->left != NULL) {
//        val += rob(root->left->left) + rob(root->left->right);
//    }
//
//    if (root->right != NULL) {
//        val += rob(root->right->left) + rob(root->right->right);
//    }
//    Total = rob(root->left) + rob(root->right);
//
//    if (val + root->val > Total) {
//      return val + root->val;
//    }
//    return Total;
//}

//
// Runtime: 4 ms
// Memory Usage: 8.5 MB
//
//#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
//typedef struct _DPR {
//  int Max;
//  int NextMax;
//  } DPR;
//
//DPR GetMax (struct TreeNode *Root) {
//
//  DPR Dt = {0, 0};
//  DPR LDt;
//  DPR RDt;
//  if (Root == NULL) {
//    return Dt;
//  }
//  LDt = GetMax (Root->left);
//  RDt = GetMax (Root->right);
//
//  Dt.Max = MAX(Root->val + LDt.NextMax + RDt.NextMax, LDt.Max + RDt.Max);
//  Dt.NextMax = LDt.Max + RDt.Max;
//  return Dt;
//}
//
//int rob(struct TreeNode* root) {
//
//  DPR Dt = GetMax (root);
//
//  return MAX(Dt.Max, Dt.NextMax);
//}


//
// Runtime: 4 ms
// Memory Usage: 8.5 MB
//
//#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
//typedef struct _DPR {
//  int Robbed;
//  int NotRobbed;
//  } DPR;
//
//DPR GetMax (struct TreeNode *Root) {
//
//  DPR Dt = {0, 0};
//  DPR LDt;
//  DPR RDt;
//  if (Root == NULL) {
//    return Dt;
//  }
//  LDt = GetMax (Root->left);
//  RDt = GetMax (Root->right);
//
//  Dt.Robbed    = Root->val + LDt.NotRobbed + RDt.NotRobbed;
//  Dt.NotRobbed = MAX (LDt.Robbed, LDt.NotRobbed) + MAX (RDt.Robbed, RDt.NotRobbed);
//
//  return Dt;
//}
//
//int rob(struct TreeNode* root) {
//
//  DPR Dt = GetMax (root);
//
//  return MAX(Dt.Robbed, Dt.NotRobbed);
//}
//
// Runtime: 8 ms
// Memory Usage: 8.8 MB
//
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

void GetMax (struct TreeNode *Root, int *Robbed, int *NotRobbed) {

  int LRobbed;
  int RRobbed;
  int LNotRobbed;
  int RNotrobbed;

  if (Root == NULL) {
    *Robbed    = 0;
    *NotRobbed = 0;
    return;
  }
  GetMax (Root->left, &LRobbed, &LNotRobbed);
  GetMax (Root->right, &RRobbed, &RNotrobbed);

  *Robbed    = Root->val + LNotRobbed + RNotrobbed;
  *NotRobbed = MAX (LRobbed, LNotRobbed) + MAX (RRobbed, RNotrobbed);
}

int rob(struct TreeNode* root) {
  int  Robbed;
  int  NotRobbed;

  GetMax (root, &Robbed, &NotRobbed);
  return MAX(Robbed, NotRobbed);
}

void
main (
  void
  )
{
//Input: root = [3,2,3,null,3,null,1]
//Output: 7
//Explanation: Maximum amount of money the thief can rob = 3 + 3 + 1 = 7.
//Input: root = [3,4,5,1,3,null,1]
//Output: 9
//Explanation: Maximum amount of money the thief can rob = 4 + 5 = 9.
  struct   TreeNode*  Head;

  Head = newNode (3);
  Head->left  = newNode (2);
  Head->right = newNode (3);
  Head->left->right = newNode (3);
  Head->right->right = newNode (1);
//
////  PrintInorder (Head);
  printf ("The max rob amount is %d\n", rob (Head));

  Head = newNode (3);
  Head->left  = newNode (4);
  Head->right = newNode (5);
  Head->left->left = newNode (1);
  Head->left->right = newNode (3);
  Head->right->right = newNode (1);

  printf ("The max rob amount is %d\n", rob (Head));

  Head = newNode (3);
  Head->left  = newNode (4);
  Head->right = newNode (100);
  Head->left->left = newNode (100);
  Head->left->right = newNode (100);
  Head->right->right = newNode (1);

  printf ("The max rob amount is %d\n", rob (Head));

}





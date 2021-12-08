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

struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}


struct  TreeNode   *mQueue[24000];
char               mStr[500000];

/** Encodes a tree to a single string. */
char* serialize(struct TreeNode* root) {
  int              Head;
  int              Tail;
  char             *Str;
  struct TreeNode  *Node;

  Str = mStr;
  Head = 0;
  Tail = 0;
  mQueue[Tail++] = root;

  while (Head < Tail) {
    Node = mQueue[Head++];
    if (Node != NULL) {
      mQueue[Tail++] = Node->left;
      mQueue[Tail++] = Node->right;
//      printf ("1. Tail is %d and Head is %d\n", Tail, Head);
      Str += sprintf (Str, "%d ", Node->val);
    } else {
//      printf ("2. Print tail\n");
      Str += sprintf (Str, "n ");
    }
  }

//[1,2,3,null,null,4,5,6,7]

  if (mStr == Str) {
    *Str = 0;
  } else {
    *(Str - 1) = 0;
  }
  return mStr;
}

/** Decodes your encoded data to tree. */
struct TreeNode* deserialize(char* data) {
  char             *Str;
  int              Head;
  int              Tail;
  int              Left;
  int              Right;
  struct TreeNode* Root;
  struct TreeNode* Node;

  if (data == NULL || *data == 'n') {
    return NULL;
  }

  Head = 0;
  Tail = 0;
  Str = strtok (data, " ");
  Root = newNode (atoi(Str));
  mQueue[Tail++] = Root;

  while (Head < Tail) {
    Node = mQueue[Head];
    if (Node != NULL) {
      Str = strtok (NULL, " ");
      if (Str != NULL && *Str != 'n') {
        Node->left = newNode (atoi (Str));
        mQueue[Tail++] = Node->left;
      }
      Str = strtok (NULL, " ");
      if (Str != NULL && *Str != 'n') {
        Node->right = newNode (atoi (Str));
        mQueue[Tail++] = Node->right;
      }
    }
    Head++;
  }
  return Root;
}
//
//Runtime: 20 ms
//Memory Usage: 21.5 MB
//
// Your functions will be called as such:
// char* data = serialize(root);
// deserialize(data);
//
// Serialization is the process of converting a data structure or object into a sequence of bits
// so that it can be stored in a file or memory buffer, or transmitted across a network connection
// link to be reconstructed later in the same or another computer environment.
//
// Design an algorithm to serialize and deserialize a binary tree. There is no restriction on how
// your serialization/deserialization algorithm should work. You just need to ensure that a binary
// tree can be serialized to a string and this string can be deserialized to the original tree structure.
//
// Clarification: The input/output format is the same as how LeetCode serializes a binary tree.
// You do not necessarily need to follow this format, so please be creative and come up with different
// approaches yourself.
//
// Input: root = [1,2,3,null,null,4,5]
// Output: [1,2,3,null,null,4,5]
//
// Input: root = []
// Output: []
//
// Input: root = [1]
// Output: [1]
//
// Input: root = [1,2]
// Output: [1,2]
//
// Runtime: 20 ms
// Memory Usage: 23.7 MB
//
void
main (
  void
  )
{
    struct TreeNode   *Head;
    struct TreeNode   *Head2;

    Head = newNode (1);
    Head->left = newNode (2);
    Head->right = newNode (3);
    Head->right->left = newNode (4);
    Head->right->right = newNode (5);

    PrintInorder (Head);
    printf ("The serialize string is \"%s\"\n", serialize (Head));

    PrintInorder (deserialize (serialize (Head)));

    printf ("The serialize string is \"%s\"\n", serialize (NULL));
    PrintInorder (deserialize (serialize (NULL)));
    Head = newNode (1);
    PrintInorder (Head);
    printf ("The serialize string is \"%s\"\n", serialize (Head));
    PrintInorder (deserialize (serialize (Head)));
    Head->left = newNode (2);
    PrintInorder (Head);
    printf ("The serialize string is \"%s\"\n", serialize (Head));
    PrintInorder (deserialize (serialize (Head)));

//[1,2,3,null,null,4,5,6,7]


    Head = newNode (1);
    Head->left = newNode (2);
    Head->right = newNode (3);
    Head->right->left = newNode (4);
    Head->right->right = newNode (5);
    Head->right->left->left = newNode (6);
    Head->right->left->right = newNode (7);

    PrintInorder (Head);
    printf ("The serialize string is \"%s\"\n", serialize (Head));

    PrintInorder (deserialize (serialize (Head)));

}





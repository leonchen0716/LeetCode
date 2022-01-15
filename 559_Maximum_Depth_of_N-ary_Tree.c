#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

struct Node {
  int val;
  int numChildren;
  struct Node** children;
};


struct Node * NewNode (int Childs) {
  struct Node  *node;

  node = malloc (sizeof (struct Node));
  node->numChildren = Childs;
  node->children = calloc (Childs, sizeof (struct Node *));

  return node;
}

void  Dfs (struct Node* root, int Level, int *MaxLevel) {
  int  Index;


  if (root == NULL || root->numChildren == 0) {
    return;
  }
  if (*MaxLevel < Level + 1) {
    *MaxLevel = Level + 1;
  }
  for (Index = 0; Index < root->numChildren; Index++) {
    Dfs (root->children[Index], Level + 1, MaxLevel);
  }
}
//
// Given a n-ary tree, find its maximum depth.
//
// The maximum depth is the number of nodes along the longest path from the root
// node down to the farthest leaf node.
//
// Nary-Tree input serialization is represented in their level order traversal,
// each group of children is separated by the null value (See examples).
//
// Runtime: 4 ms
// Memory Usage: 7 MB
//
int maxDepth(struct Node* root) {
  int  MaxLevel;

  if (root == NULL) {
    return 0;
  }
  MaxLevel = 1;
  Dfs (root, 1, &MaxLevel);

  return MaxLevel;
}
//
// Example 1:
//
// Input: root = [1,null,3,2,4,null,5,6]
// Output: 3
// Example 2:
//
// Input: root = [1,null,2,3,4,5,null,null,6,7,null,8,null,9,10,null,null,11,null,12,null,13,null,null,14]
// Output: 5
//
void
main (
  void
  )
{
  struct Node *Root;

  Root = NewNode (3);
  Root->children[0] = NewNode (2);
  Root->children[1] = NewNode (0);
  Root->children[2] = NewNode (0);
  Root->children[0]->children[0] = NewNode (0);
  Root->children[0]->children[1] = NewNode (0);

  printf ("maxDepth is %d\n", maxDepth (Root));

  Root = NewNode (4);
  Root->children[0] = NewNode (0);
  Root->children[1] = NewNode (2);
  Root->children[2] = NewNode (1);
  Root->children[3] = NewNode (2);
  Root->children[1]->children[0] = NewNode (0);
  Root->children[1]->children[1] = NewNode (1);
  Root->children[2]->children[0] = NewNode (1);
  Root->children[3]->children[0] = NewNode (1);
  Root->children[3]->children[1] = NewNode (0);
  Root->children[1]->children[1]->children[0] = NewNode (1);
  Root->children[2]->children[0]->children[0] = NewNode (0);
  Root->children[3]->children[0]->children[0] = NewNode (0);
  Root->children[1]->children[1]->children[0]->children[0] = NewNode (0);

  printf ("maxDepth is %d\n", maxDepth (Root));

}
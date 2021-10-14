#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


struct Node {
    int val;
    int numNeighbors;
    struct Node** neighbors;
};

struct Node *
AllocateNode (int val, int Neighbors) {
  struct   Node   *ReturnNode;

  ReturnNode = (struct Node *)calloc (1, sizeof (struct Node));
  ReturnNode->val = val;
  if (Neighbors != 0) {
    ReturnNode->numNeighbors = Neighbors;
    ReturnNode->neighbors = (struct Node **) malloc (Neighbors *sizeof (struct Node*));
  }
  return ReturnNode;
}

void
printNode (struct Node *Cur) {
  int  Index;

  for (Index = 0; Index < Cur->numNeighbors; Index++) {
    printf ("The %d has neighbor %d\n", Cur->val, Cur->neighbors[Index]->val);
  }

}

struct Node *
CopyNode (struct Node *Src) {
  struct   Node   *ReturnNode;

  ReturnNode = (struct Node *)calloc (1, sizeof (struct Node));
  ReturnNode->val = Src->val;
  if (Src->numNeighbors != 0) {
    ReturnNode->numNeighbors = Src->numNeighbors;
    ReturnNode->neighbors = (struct Node **) malloc (Src->numNeighbors * sizeof (struct Node*));
    memcpy (ReturnNode->neighbors, Src->neighbors, Src->numNeighbors * sizeof (struct Node*));
  }
  return ReturnNode;
}
//
// Given a reference of a node in a connected undirected graph.
//
// Return a deep copy (clone) of the graph.
//
// Each node in the graph contains a value (int) and a list (List[Node]) of its neighbors.
//
// For simplicity, each node's value is the same as the node's index (1-indexed). For example,
// the first node with val == 1, the second node with val == 2, and so on. The graph is represented
// in the test case using an adjacency list.
//
// An adjacency list is a collection of unordered lists used to represent a finite graph. Each list
// describes the set of neighbors of a node in the graph.
//
// The given node will always be the first node with val = 1. You must return the copy of the given
// node as a reference to the cloned graph.
//
struct Node *cloneGraph(struct Node *s) {
  struct   Node **Allocated;
  struct   Node **Queue;
  struct   Node *Cur;
  struct   Node *Ret;
  int      Start;
  int      End;
  int      Index;

	if (s == NULL) {
	  return 0;
	}
	Allocated = (struct Node **)calloc (101, sizeof(struct Node *));
  Queue     = (struct Node **)calloc (101, sizeof(struct Node *));

  Start = 0;
  End = 0;

  Queue[End] = CopyNode (s);
  Ret        = Queue[End];
  End++;
  while (Start < End) {
    Cur = Queue[Start++];
    for (Index = 0; Index < Cur->numNeighbors; Index++) {
      if (Allocated[Cur->neighbors[Index]->val] != NULL) {
        continue;
      }
      Cur->neighbors[Index] = CopyNode (Cur->neighbors[Index]);
      Queue[End++] = Cur->neighbors[Index];
      Allocated[Cur->neighbors[Index]->val] = Cur->neighbors[Index];
    }
  }
  free (Allocated);
  free (Queue);
  return Ret;
}

int
main (
  void
  )
{
  struct Node   *Node1;
  struct Node   *Node2;
  struct Node   *Node3;
  struct Node   *Node4;
  struct Node   *Node5;
  struct Node   *Node6;
  struct Node   *Node7;
  struct Node   *Node8;

  Node1 = AllocateNode (1, 2);
  Node2 = AllocateNode (2, 2);
  Node3 = AllocateNode (3, 2);
  Node4 = AllocateNode (4, 2);
  Node1->neighbors[0] = Node2;
  Node1->neighbors[1] = Node4;
  Node2->neighbors[0] = Node3;
  Node2->neighbors[1] = Node4;
  Node3->neighbors[0] = Node4;
  Node3->neighbors[1] = Node2;
  Node4->neighbors[0] = Node1;
  Node4->neighbors[1] = Node3;
//  printf ("The Node1 val is %d\n", Node1->val);
//  printf ("The Node2 val is %d\n", Node2->val);
//  printf ("The Node3 val is %d\n", Node3->val);
//  printf ("The Node4 val is %d\n", Node4->val);
  printNode (Node1);
  printNode (Node2);
  printNode (Node3);
  printNode (Node4);

  Node5 = cloneGraph (Node1);
  printNode (Node5);
  Node6 = Node5->neighbors[0];
  Node7 = Node5->neighbors[1];
  printNode (Node6);
  printNode (Node7);
  Node8 = Node6->neighbors[0];
  printNode (Node8);
}
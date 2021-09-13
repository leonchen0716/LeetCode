#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node *next;
    struct Node *random;
};

struct Node * CreateNode (int Val) {

  struct Node *NewNode;

  NewNode = (struct Node *)malloc (sizeof (struct Node));
  NewNode->val    = Val;
  NewNode->next   = NULL;
  NewNode->random = NULL;

  return NewNode;
}

void printRandomNodes (struct Node *Head) {
  struct Node  *Cur;

  Cur = Head;

  while (Cur != NULL) {
    printf ("The vlaue of the node is %09d and the value of random node is %09d\n", Cur->val, Cur->random != NULL ?  Cur->random->val : -9999999);
    Cur = Cur->next;
  }

}

//
// A linked list of length n is given such that each node contains an additional random pointer,
// which could point to any node in the list, or null.
//
// Construct a deep copy of the list. The deep copy should consist of exactly n brand new nodes,
// where each new node has its value set to the value of its corresponding original node. Both the
// next and random pointer of the new nodes should point to new nodes in the copied list such that
// the pointers in the original list and copied list represent the same list state. None of the
// pointers in the new list should point to nodes in the original list.
//
// For example, if there are two nodes X and Y in the original list, where X.random --> Y, then for
//   the corresponding two nodes x and y in the copied list, x.random --> y.
//
// Return the head of the copied linked list.
//
// The linked list is represented in the input/output as a list of n nodes. Each node is represented
// as a pair of [val, random_index] where:
//
// val: an integer representing Node.val
// random_index: the index of the node (range from 0 to n-1) that the random pointer points to, or null
// if it does not point to any node.
//
// Your code will only be given the head of the original linked list.
//
// Input: head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
// Output: [[7,null],[13,0],[11,4],[10,2],[1,0]]
//
struct Node* copyRandomList(struct Node* head) {
  struct Node  *Cur;
  struct Node  *New;
  struct Node  *Next;
  struct Node  *CopiedHead;
  if (head == NULL) {
    return NULL;
  }
  //
  // Append copied nodes to original nodes.
  //
  Cur = head;
  while (Cur != NULL) {
    Next = Cur->next;
    New = (struct Node *)malloc (sizeof (struct Node));
    New->val    = Cur->val;
    New->random = NULL;
    New->next   = Next;
    Cur->next = New;
    Cur = Next;
  }
  //
  // Set random nodes in copied nodes according to random in original nodes.
  //
  Cur = head;
  while (Cur != NULL) {
    Next = Cur->next;
    if (Cur->random != NULL) {
      Next->random = Cur->random->next;
    }
    Cur = Next->next;
  }
  //
  // Seperate original list and copied list from this big list.
  //
  Cur = head;
  CopiedHead = Cur->next;
  Next = NULL;
  while (Cur != NULL) {
    if (Next != NULL) {
      Next->next = Cur->next;
    }
    Next = Cur->next;
    Cur->next = Next->next;
    Cur = Next->next;
  }

  return CopiedHead;
}
int
main (
  void
  )
{
  struct Node *Head;
  struct Node *Node1;
  struct Node *Node2;
  struct Node *Node3;
  struct Node *Node4;
  struct Node *CopiedHead;

  Head = CreateNode(7);
  Node1 = CreateNode(13);
  Node2 = CreateNode(11);
  Node3 = CreateNode(10);
  Node4 = CreateNode(1);
  Head->next = Node1;
  Node1->next = Node2;
  Node2->next = Node3;
  Node3->next = Node4;
  Node4->next = NULL;

  Node1->random = Head;
  Node2->random = Node4;
  Node3->random = Node2;
  Node4->random = Head;

  printRandomNodes (Head);
  CopiedHead = copyRandomList (Head);
  printRandomNodes (CopiedHead);
  printRandomNodes (Head);
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


struct ListNode {
    int val;
    struct ListNode *next;
};

PrintList (struct ListNode* Head) {
  struct ListNode  *Node;

  printf ("\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n");
}

void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}

struct ListNode * NewNode (int Val) {
  struct ListNode *NewNode;

  NewNode = (struct ListNode *)malloc (sizeof(struct ListNode));
  NewNode->val  = Val;
  NewNode->next = NULL;

  return NewNode;
}

//
// Given the head of a linked list and an integer val, remove all the nodes of the
// linked list that has Node.val == val, and return the new head.
//
// Input: head = [1,2,6,3,4,5,6], val = 6
// Output: [1,2,3,4,5]
//
// Input: head = [], val = 1
// Output: []
//
// Input: head = [7,7,7,7], val = 7
// Output: []
//
// Runtime: 12 ms
// Memory Usage: 7.9 MB
//
//
struct ListNode* removeElements(struct ListNode* head, int val){
  struct ListNode  DummyNode;
  struct ListNode  *Pre;
  struct ListNode  *Cur;

  DummyNode.next = head;
  Pre = &DummyNode;
  Cur = head;

  while (Cur != NULL) {
    if (Cur->val == val) {
      Pre->next = Cur->next;
      Cur = Cur->next;
    } else {
      Pre = Cur;
      Cur = Cur->next;
    }
  }
  return DummyNode.next;
}


void
main (
  void
  )
{
  struct ListNode  *Head;

  Head = NewNode (1);
  InsertNode (Head, NewNode (2));
  InsertNode (Head, NewNode (6));
  InsertNode (Head, NewNode (3));
  InsertNode (Head, NewNode (4));
  InsertNode (Head, NewNode (5));
  InsertNode (Head, NewNode (6));
  PrintList (Head);
  Head = removeElements (Head, 6);
  PrintList (Head);

  PrintList (NULL);
  Head = removeElements (NULL, 1);
  PrintList (Head);

  Head = NewNode (7);
  InsertNode (Head, NewNode (7));
  InsertNode (Head, NewNode (7));
  InsertNode (Head, NewNode (7));
  PrintList (Head);
  Head = removeElements (Head, 7);
  PrintList (Head);
}
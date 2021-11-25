#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
//
// Given the head of a singly linked list, group all the nodes with odd indices together followed by
// the nodes with even indices, and return the reordered list.
//
// The first node is considered odd, and the second node is even, and so on.
//
// Note that the relative order inside both the even and odd groups should remain as it was in the input.
//
// You must solve the problem in O(1) extra space complexity and O(n) time complexity.
//
// Input: head = [1,2,3,4,5]
// Output: [1,3,5,2,4]
//
// Input: head = [2,1,3,5,6,4,7]
// Output: [2,3,6,7,1,5,4]
//
// Runtime: 4 ms
// Memory Usage: 6.8 MB
//
struct ListNode* oddEvenList(struct ListNode* head){
  struct ListNode     OddHead;
  struct ListNode     EvenHead;
  struct ListNode     *Node;
  struct ListNode     *OddEnd;
  struct ListNode     *EvneEnd;
  int                 Count;

  if (head == NULL || head->next == NULL) {
    return head;
  }

  //
  // The solution is very straighward.
  // Seperate the list to odd and even list and then append even list to
  // odd list.
  //
  OddHead.next = head;
  EvenHead.next = head->next;
  OddEnd  = head;
  EvneEnd = head->next;

  Node = head->next->next;
  Count = 3;
  while (Node != NULL) {
    if (Count & 1) {
      OddEnd->next = Node;
      OddEnd = OddEnd->next;
    } else {
      EvneEnd->next = Node;
      EvneEnd = EvneEnd->next;
    }
    Count++;
    Node = Node->next;
  }
  OddEnd->next = EvenHead.next;
  EvneEnd->next = NULL;
  return OddHead.next;
}

int
main (
  void
  )
{

// Input: head = [1,2,3,4,5]
// Output: [1,3,5,2,4]
//
// Input: head = [2,1,3,5,6,4,7]
// Output: [2,3,6,7,1,5,4]
//
  struct ListNode *Head;

   Head = NewNode (1);
   InsertNode (Head, NewNode (2));
   InsertNode (Head, NewNode (3));
   InsertNode (Head, NewNode (4));
   InsertNode (Head, NewNode (5));
   PrintList (Head);
   Head = oddEvenList (Head);
   PrintList (Head);

   Head = NewNode (2);
   InsertNode (Head, NewNode (1));
   InsertNode (Head, NewNode (3));
   InsertNode (Head, NewNode (5));
   InsertNode (Head, NewNode (6));
   InsertNode (Head, NewNode (4));
   InsertNode (Head, NewNode (7));
   PrintList (Head);
   Head = oddEvenList (Head);
   PrintList (Head);
}









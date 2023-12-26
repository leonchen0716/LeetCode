#include <stdio.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */


void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}
//
// Runtime
// Details
// 2ms
// Beats 74.98%of users with C
// Memory
// Details
// 6.88MB
// Beats 65.54%of users with C
//
struct ListNode* rotateRight(struct ListNode* head, int k){
  int              Deepth;
  struct ListNode  *Node;
  struct ListNode  *NextNode;
  int              NthFromStart;
  int              RotateTime;
  struct ListNode  dummyHead;
  struct ListNode  *EndNode;
  //
  // Handle the special case...
  //
  if (head == NULL || head->next == NULL) {
    return head;
  }
  //
  // calculate list deepth first.
  //
  for (Deepth = 1, Node = head; Node->next != NULL; Node = Node->next, Deepth++);
  EndNode = Node;
  RotateTime = k % Deepth;
  if (RotateTime == 0) {
    return head;
  }
  NthFromStart = Deepth - RotateTime;
  for (Deepth = 1, Node = head; Node->next != NULL; Node = Node->next, Deepth++) {
    if (Deepth == NthFromStart) {
      NextNode = Node->next;
      dummyHead.next = NextNode;
      Node->next = NULL;
      EndNode->next = head;
      break;
    }
  }
  return dummyHead.next;
}

int
main (
  void
  )
{

  struct ListNode Head = {1};
  struct ListNode Node1 = {2};
  struct ListNode Node2 = {3};
  struct ListNode Node3 = {4};
  struct ListNode Node4 = {5};
  struct ListNode *Node;
  struct ListNode Head2= {0};
  struct ListNode Node21 = {1};
  struct ListNode Node22 = {2};

  InsertNode (&Head, &Node1);
  InsertNode (&Head, &Node2);
  InsertNode (&Head, &Node3);
  InsertNode (&Head, &Node4);

  printf ("\nprint nodes ...\n");
  for (Node = &Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Node = rotateRight(&Head, 2);

  printf ("\nprint nodes ...\n");
  for (; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);

  printf ("\nprint nodes ...\n");
  for (Node = &Head2; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Node = rotateRight(&Head2, 4);

  printf ("\nprint nodes ...\n");
  for (; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }


}
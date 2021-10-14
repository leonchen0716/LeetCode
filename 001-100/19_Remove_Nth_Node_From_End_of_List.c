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

struct ListNode* removeNthFromEnd(struct ListNode* head, int n){

  int              Deepth;
  struct ListNode  *Node;
  int              NthFromStart;

  //
  // Handle the special case...
  //
  if (head == NULL || (head->next == NULL && n == 1)) {
    return NULL;
  }
  //
  // calculate list deepth first.
  //
  for (Deepth = 1, Node = head; Node->next != NULL; Node = Node->next, Deepth++);
  //
  // n shoulde be not larger than Deepth....
  //
  if (n > Deepth) {
    return head;
  }
  //
  // Handle the case to remove head.
  //
  if (n == Deepth) {
    return head->next;
  }
  //
  // Remove the NthFromEnd item according to the item of NthFromStart
  //
  NthFromStart = Deepth - n;
  for (Deepth = 1, Node = head; Node->next != NULL; Node = Node->next, Deepth++) {
    if (Deepth == NthFromStart) {
      Node->next = Node->next->next;
      return head;
    }
  }
  return head;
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
  struct ListNode Node5 = {6};
  struct ListNode *Node;

  InsertNode (&Head, &Node1);
  InsertNode (&Head, &Node2);
  InsertNode (&Head, &Node3);
  InsertNode (&Head, &Node4);
  InsertNode (&Head, &Node5);

  printf ("\nprint nodes ...\n");
  for (Node = &Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Node = removeNthFromEnd(&Head, 1);

  printf ("\nprint nodes ...\n");
  for (; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

}
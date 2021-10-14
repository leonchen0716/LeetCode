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

//struct ListNode* mergeTwoLists_sample (struct ListNode* l1, struct ListNode* l2){
//  struct ListNode dummyHead;
//  dummyHead.next = NULL;
//  struct ListNode *ans = &dummyHead;
//
//  while(l1 || l2) {
//      if(l1 && l2) {
//          if(l1->val <= l2->val) {
//              ans->next = l1;
//              l1=l1->next;
//          } else {
//              ans->next = l2;
//              l2=l2->next;
//          }
//      } else if(!l1) {
//          ans->next = l2;
//          break;
//      } else {
//          ans->next = l1;
//          break;
//      }
//      ans = ans->next;
//  }
//  return dummyHead.next;
//}

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */


struct ListNode* swapPairs(struct ListNode* head){
  struct ListNode DummyHead;
  struct ListNode *Node;
  struct ListNode *NextNode;
  struct ListNode *PreNode;

  if (head == NULL) {
    return NULL;
  }
  if (head->next == NULL) {
    return head;
  }
  PreNode = &DummyHead;
  Node = head;
  while (Node !=NULL && Node->next != NULL) {
    NextNode = Node->next;
    Node->next = NextNode->next;
    NextNode->next = Node;
    PreNode->next = NextNode;
    PreNode = Node;
    Node = Node->next;
  }

  return DummyHead.next;
}



int
main (
  void
  )
{

  struct ListNode Head1 = {1};
  struct ListNode Node11 = {2};
  struct ListNode Node12 = {3};
  struct ListNode Node13 = {4};
//  struct ListNode Head2 = {1};
//  struct ListNode Node21 = {3};
//  struct ListNode Node22 = {4};
//  struct ListNode Head3 = {-9};
//  struct ListNode Node31 = {3};
//  struct ListNode Head4 = {5};
//  struct ListNode Node41 = {7};
  struct ListNode *Node;
  struct ListNode *Head;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  printf ("\nprint nodes ...\n");
  for (Node = &Head1; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Head = swapPairs (&Head1);
  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
//  InsertNode (&Head2, &Node21);
//  InsertNode (&Head2, &Node22);
//
//  printf ("\nprint nodes ...\n");
//  for (Node = &Head2; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
//
//  Head = mergeTwoLists (&Head1, &Head2);
//  printf ("\nprint nodes ...\n");
//  for (Node = Head; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
//
//  InsertNode (&Head3, &Node31);
//
//  printf ("\nprint nodes ...\n");
//  for (Node = &Head3; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
//  InsertNode (&Head4, &Node41);
//  printf ("\nprint nodes ...\n");
//  for (Node = &Head4; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
//
//  Head = mergeTwoLists (&Head3, &Head4);
//  printf ("\nprint nodes ...\n");
//  for (Node = Head; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }


}
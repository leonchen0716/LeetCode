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
// Rutime 0 ms      : beat 100%
// Memory 7.04MB    : Beats 5.62%
//
struct ListNode* mergeTwoLists_sample (struct ListNode* l1, struct ListNode* l2){
  struct ListNode dummyHead;
  dummyHead.next = NULL;
  struct ListNode *ans = &dummyHead;

  while(l1 || l2) {
      if(l1 && l2) {
          if(l1->val <= l2->val) {
              ans->next = l1;
              l1=l1->next;
          } else {
              ans->next = l2;
              l2=l2->next;
          }
      } else if(!l1) {
          ans->next = l2;
          break;
      } else {
          ans->next = l1;
          break;
      }
      ans = ans->next;
  }
  return dummyHead.next;
}
//
//   Runtime 4 ms      : Beats 51.10%
//   Memory 6.3 MB     : Beats 62.38%
//
struct ListNode* mergeTwoLists(struct ListNode* l1, struct ListNode* l2){
   struct ListNode   *Head;
   struct ListNode   *Other;
   struct ListNode   *TempH;
   struct ListNode   *OtherNext;
   struct ListNode   *TempHNext;
   if (l1 == NULL) {
     return l2;
   }
   if (l2 == NULL) {
     return l1;
   }
   //
   // Detremine which list is head first.
   //
   Head = l1->val <= l2->val ? l1 : l2;
   Other =  Head != l1 ? l1 : l2;
   TempH = Head;
   TempHNext;


   while (Other != NULL &&  TempH != NULL) {
     //
     // Skip the same value item and go to latest item.
     //
     while (TempH->next != NULL && TempH->val == TempH->next->val) {
       TempH = TempH->next;
     }
     //
     // go to item which want to insert new item (Next is larager than the
     // item in other list)
     //
     while (TempH->next != NULL && TempH->next->val <= Other->val) {
       TempH = TempH->next;
     }
     TempHNext   = TempH->next;
     TempH->next = Other;
     //
     // End the parsing, if TempHNext already reach to end.
     //
     if (TempHNext == NULL) {
       TempH = NULL;
       break;
     }
     //
     // Go to itme in other list which want to next to the item in head list.
     //
     while (Other->next != NULL && Other->next->val <= TempHNext->val) {
       Other = Other->next;
     }
     OtherNext   = Other->next;
     Other->next = TempHNext;
     TempH       = TempHNext;
     Other       = OtherNext;
     //
     //  If Other and Header are not NULL, TempH->Val must be smaller than Other->Val
     //
   }
   return Head;
             }

int
main (
  void
  )
{

  struct ListNode Head1 = {1};
  struct ListNode Node11 = {2};
  struct ListNode Node12 = {4};
  struct ListNode Head2 = {1};
  struct ListNode Node21 = {3};
  struct ListNode Node22 = {4};
  struct ListNode Head3 = {-9};
  struct ListNode Node31 = {3};
  struct ListNode Head4 = {5};
  struct ListNode Node41 = {7};
  struct ListNode *Node;
  struct ListNode *Head;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  printf ("\nprint nodes ...\n");
  for (Node = &Head1; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);

  printf ("\nprint nodes ...\n");
  for (Node = &Head2; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

  Head = mergeTwoLists (&Head1, &Head2);
  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

  InsertNode (&Head3, &Node31);

  printf ("\nprint nodes ...\n");
  for (Node = &Head3; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  InsertNode (&Head4, &Node41);
  printf ("\nprint nodes ...\n");
  for (Node = &Head4; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

  Head = mergeTwoLists (&Head3, &Head4);
  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }


}
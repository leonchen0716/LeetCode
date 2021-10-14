#include <stdio.h>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2){
    struct ListNode*  TotalHead;
    struct ListNode*  Current;
    struct ListNode*  Next;
    int               Carry;

    TotalHead = NULL;
    Carry = 0;
    while (1) {
      if (l1 == NULL && l2 == NULL) {
          break;
      }
      Next = (struct ListNode*) malloc (sizeof (struct ListNode));
      Next->next = NULL;
      if (TotalHead == NULL) {
        TotalHead = Next;
        Current = Next;
      } else {
        Current->next = Next;
        Current = Next;
      }
      if (Carry == 1) {
        Current->val = 1;
        Carry = 0;
      } else {
        Current->val = 0;
      }
      if (l1 != NULL) {
        Current->val += l1->val;
        l1 = l1->next;
      }
      if (l2 != NULL) {
        Current->val += l2->val;
        l2 = l2->next;
      }
      if (Current->val >=10) {
        Carry = 1;
        Current->val -= 10;
      }
    }
    if (Carry == 1) {
      Next = (struct ListNode*) malloc (sizeof (struct ListNode));
      Next->next = NULL;
      Current->next = Next;
      Current = Next;
      Current->val = 1;
      Carry = 0;
    }
    return TotalHead;
}


PrintL3 (
  struct ListNode  *L3
  )
{
  int Count;

  Count =0;
  while (1) {
   if (L3 == NULL || Count > 5) {
     break;
   }
   printf ("\n%d", L3->val);
   L3 = L3->next;
   Count ++;
  }

}

int
main (
  void
  )
{

  struct ListNode  L1;
  struct ListNode  L2;
  struct ListNode  *L3;

  L1.val = 8;
  L2.val = 9;
  L1.next = NULL;
  L2.next = NULL;
  system("pause");
  L3 = addTwoNumbers (&L1, &L2);
  system("pause");
  PrintL3 (L3);
  return 0;
}
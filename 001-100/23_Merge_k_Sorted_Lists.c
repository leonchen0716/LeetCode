#include <stdio.h>
#include <stdbool.h>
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
// ========================================== Non-Recursion Version 8ms Start ===========================================
//
//struct ListNode* merge2Lists (struct ListNode* l1, struct ListNode* l2){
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
//
//struct ListNode* mergeKLists(struct ListNode** lists, int listsSize){
//    if (listsSize == 0) {
//        return NULL;
//    }
//
//    if (listsSize == 1) {
//        return lists[0];
//    }
//
//    struct ListNode* mergedList;
//    int curSize = listsSize;
//    struct ListNode** curLists = (struct ListNode**)malloc(sizeof(struct ListNode*) * listsSize);
//
//    for (int i=0; i < listsSize; i++) {
//        curLists[i] = lists[i];
//    }
//
//    while (curSize > 1) {
//        for (int i=0, listCnt=0; i < curSize; i+=2, listCnt++) {
//            if (i+1 == curSize) {
//                curLists[listCnt] = curLists[i];
//                continue;
//            }
//
//            mergedList = merge2Lists(curLists[i], curLists[i+1]);
//            curLists[listCnt] = mergedList;
//        }
//
//        curSize = (curSize % 2) ? ((curSize/2) + 1) : (curSize/2);
//    }
//
//    mergedList = curLists[0];
//    free(curLists);
//    return mergedList;
//}
//
// ========================================== Non-Recursion Version 8ms End ===========================================
//
//
// ========================================== Recursion Version 12ms Start ===========================================
//
///**
// * Definition for singly-linked list.
// * struct ListNode {
// *     int val;
// *     struct ListNode *next;
// * };
// */
//struct ListNode* merge2Lists(struct ListNode* left_list, struct ListNode* right_list) {
//    if (left_list == NULL) {
//        return right_list;
//    }
//    if (right_list == NULL) {
//        return left_list;
//    }
//    struct ListNode* sorted;
//    if (left_list->val < right_list->val) {
//        sorted = left_list;
//        sorted->next = merge2Lists(left_list->next, right_list);
//    } else {
//        sorted = right_list;
//        sorted->next = merge2Lists(left_list, right_list->next);
//    }
//    return sorted;
//}
//
//struct ListNode* mergeKLists(struct ListNode** lists, int listsSize){
//    if (listsSize == 0) {
//        return NULL;
//    } else if (listsSize == 1) {
//        return *lists;
//    } else {
//        struct ListNode* left_list = mergeKLists(lists, listsSize / 2);
//        struct ListNode* right_list = mergeKLists(lists + listsSize / 2, (listsSize + 1) / 2);
//        return merge2Lists(left_list, right_list);
//    }
//}
//
// ========================================== Recursion Version 12ms End ===========================================
//
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

//
// The method is very slow. It need spend about 360ms.
// We can merge 2 lists , 2 lists.... . Finally, the K lists
// we be combined to 1 list.
// The perfomrance is better. becasue we needn't traverse all of head
// in the all lists to find minimax value when we want to insert node.
// Copy the sample code from Leetcode to reference.
// Non-recusion version is 8ms and recursion version is 12ms
//
struct ListNode* mergeKLists(struct ListNode** lists, int listsSize){
  struct ListNode DummyHead;
  struct ListNode *Ans;
  bool            Found;
  int             Index;
  int             MinValue;
  int             MinIndex;

  if (listsSize == 0) {
    return NULL;
  }
  if (listsSize == 1) {
    return lists[0];
  }
  Ans = &DummyHead;
  Ans->next = NULL;
  Found = true;
  MinValue = 10000;
  while(Found) {
    Found = false;
    for (Index = 0; Index < listsSize; Index++) {
      if (lists[Index] != NULL && lists[Index]->val <= MinValue) {
        MinIndex = Index;
        MinValue = lists[Index]->val;
        Found = true;
      }
    }
    if (Found) {
      Ans->next = lists[MinIndex];
      lists[MinIndex] = lists[MinIndex]->next;
      Ans = Ans->next;
    }
    MinValue = 10000;
  }
  return DummyHead.next;
}



int
main (
  void
  )
{
  struct ListNode  *ListHead[3] = {NULL};
  struct ListNode Head1 = {1};
  struct ListNode Node11 = {4};
  struct ListNode Node12 = {5};
  struct ListNode Head2 = {1};
  struct ListNode Node21 = {3};
  struct ListNode Node22 = {4};
  struct ListNode Head3 = {2};
  struct ListNode Node31 = {6};
  struct ListNode *Head;
  struct ListNode *Node;

  //[[1,4,5],[1,3,4],[2,6]]
  ListHead[0] = &Head1;
  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  ListHead[1] = &Head2;
  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);
  ListHead[2] = &Head3;
  InsertNode (&Head3, &Node31);
  printf ("\nprint nodes ...\n");
  for (Node = ListHead[0]; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n\n");
  for (Node = ListHead[1]; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n\n");
  for (Node = ListHead[2]; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n\n");
  Head = mergeKLists (ListHead, 3);
  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

  return 0;
}
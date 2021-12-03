#include <iostream>
using namespace std;


class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};


void PrintList (Node* Head) {
  Node  *node;

  printf ("\n");
  for (node = Head; node != NULL; node = node->next) {
    printf ("%d  ", node->val);
  }
  printf ("\n");
}

Node * CreateNode (int Val) {
  Node *node;

  node = new Node ();
  node->val = Val;
  node->prev = NULL;
  node->next = NULL;
  node->child = NULL;

  return node;
}
//
// You are given a doubly linked list, which contains nodes that have a next pointer, a
// previous pointer, and an additional child pointer. This child pointer may or may not
// point to a separate doubly linked list, also containing these special nodes. These
// child lists may have one or more children of their own, and so on, to produce a
// multilevel data structure as shown in the example below.
//
// Given the head of the first level of the list, flatten the list so that all the nodes
// appear in a single-level, doubly linked list. Let curr be a node with a child list.
// The nodes in the child list should appear after curr and before curr.next in the
// flattened list.
//
// Return the head of the flattened list. The nodes in the list must have all of their
// child pointers set to null.
//
class Solution {
public:
    Node* flatten(Node* head) {
      Node *Cur;
      Node *Next;

      Cur  = head;
      Next = NULL;

      while (Cur != NULL) {
        if (Cur->child != NULL) {
          Next = Cur->next;
          Cur->child->prev = Cur;
          Cur->next = flatten (Cur->child);
          cur->child = NULL;
          while (Cur->next != NULL) {
            Cur = Cur->next;
          }
          Cur->next = Next;
          if (Next != NULL) {
            Next->prev = Cur;
          }
        }
        Cur = Cur->next;
      }
      return head;
    }
//        Node* temp = NULL;
//        Node* cur = head;
//
//        while(cur){
//            if(cur->child) {
//                // store next ptr in temp
//                temp = cur->next;
//
//                // Set prev of child to cur
//                cur->child->prev = cur;
//                //flatten child and point cur next to flatten child list
//                cur->next = flatten(cur->child);
//                cur->child = NULL;
//                // Iterate through the cur list to go to tail
//                while(cur->next) {
//                    cur = cur->next;
//                }
//                //point tail of the child list to original next pointer
//                cur->next = temp;
//                if(temp)
//                    temp->prev = cur;
//            }
//            cur = cur->next;
//        }
//
//        return head;
//    }
};


//
//Input: head = [1,2,3,4,5,6,null,null,null,7,8,9,10,null,null,11,12]
//Output: [1,2,3,7,8,11,12,9,10,4,5,6]
//Explanation: The multilevel linked list in the input is shown.
//After flattening the multilevel linked list it becomes:
//
//Input: head = [1,2,null,3]
//Output: [1,3,2]
//Explanation: The multilevel linked list in the input is shown.
//After flattening the multilevel linked list it becomes:
//
//Input: head = []
//Output: []
//Explanation: There could be empty list in the input.
//
void
main (
  void
  )
{
  Node      *head;
  Solution  *MyFun;

  head                                     = CreateNode (1);
  head->next                               = CreateNode (2);
  head->next->prev                         = head;
  head->next->next                         = CreateNode (3);
  head->next->next->prev                   = head->next;
  head->next->next->next                   = CreateNode (4);
  head->next->next->next->prev             = head->next->next;
  head->next->next->next->next             = CreateNode (5);
  head->next->next->next->next->prev       = head->next->next->next;
  head->next->next->next->next->next       = CreateNode (6);
  head->next->next->next->next->next->prev = head->next->next->next->next;


  head->next->next->child                           = CreateNode (7);
  head->next->next->child->next                     = CreateNode (8);
  head->next->next->child->next->prev               = head->next->next->child;
  head->next->next->child->next->next               = CreateNode (9);
  head->next->next->child->next->next->prev         = head->next->next->child->next;
  head->next->next->child->next->next->next         = CreateNode (10);
  head->next->next->child->next->next->next->prev   = head->next->next->child->next->next;
  head->next->next->child->next->child              = CreateNode (11);
  head->next->next->child->next->child->next        = CreateNode (12);
  head->next->next->child->next->child->next->prev  = head->next->next->child->next->child;

  printf ("head is %d\n", head->val);
  printf ("head is %d\n", head->next->prev->val);
  printf ("head->next is %d\n", head->next->val);

  PrintList (head);
  PrintList (head->next->next->child);
  PrintList (head->next->next->child->next->child);
  MyFun = new Solution ();
  PrintList (MyFun->flatten (head));
}
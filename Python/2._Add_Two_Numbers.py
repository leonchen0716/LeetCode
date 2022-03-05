from typing import List
from typing import Optional

# Definition for singly-linked list.

class ListNode:
     def __init__(self, val=0, next=None):
         self.val = val
         self.next = next

def printList (List: ListNode):
  print ("")
  while (List):
    print (List.val, end = '  ')
    List = List.next

class Solution:
  '''
    You are given two non-empty linked lists representing two non-negative integers.
    The digits are stored in reverse order, and each of their nodes contains a single digit.
    Add the two numbers and return the sum as a linked list.

    You may assume the two numbers do not contain any leading zero, except the number 0 itself.
  '''
  #  Runtime: 84 ms
  #  Memory Usage: 13.9 MB
  def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
    Head = ListNode (0)
    Cur  = Head
    Carry = 0
    while l1 or l2 or Carry != 0:
      if (l1):
        Carry += l1.val
        l1 = l1.next
      if (l2):
        Carry += l2.val
        l2 = l2.next
      Cur.next = ListNode (Carry % 10)
      Cur = Cur.next
      Carry = Carry // 10
    return Head.next

'''
Example 1:
Input: l1 = [2,4,3], l2 = [5,6,4]
Output: [7,0,8]
Explanation: 342 + 465 = 807.
Example 2:

Input: l1 = [0], l2 = [0]
Output: [0]
Example 3:

Input: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
Output: [8,9,9,9,0,0,0,1]
'''
if __name__ ==  '__main__':

  S = Solution ();

  List1 = ListNode (2)
  Cur = List1
  Cur.next = ListNode (4)
  Cur = Cur.next
  Cur.next = ListNode (3)
  Cur = Cur.next
  printList (List1)
  List2 = ListNode (5)
  Cur = List2
  Cur.next = ListNode (6)
  Cur = Cur.next
  Cur.next = ListNode (4)
  Cur = Cur.next
  printList (List2)

  printList (S.addTwoNumbers (List1, List2));


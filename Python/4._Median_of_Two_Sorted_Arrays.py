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
    Given two sorted arrays nums1 and nums2 of size m and n respectively, return the median of the two sorted arrays.
    The overall run time complexity should be O(log (m+n)).
    '''
    # Runtime 69 ms
    # Beats 97.01% of users with Python3
    # Memory 17.03 MB
    # Beats 39.95% of users with Python3
    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
        if len (nums1) > len (nums2):
            nums1, nums2 = nums2, nums1
        Low = 0
        High = len (nums1)
        while Low <= High:
            Partition1 = (Low + High) // 2
            Partition2 = (len (nums1) + len (nums2) + 1) // 2 - Partition1
            MaxLeft1   = nums1[Partition1 - 1] if Partition1 > 0 else -1000001
            MinRight1  = nums1[Partition1] if Partition1 < len (nums1)  else 1000001
            MaxLeft2   = nums2[Partition2 - 1] if Partition2 > 0 else -1000001
            MinRight2  = nums2[Partition2] if Partition2 < len (nums2)  else 1000001
            if MinRight1 < MaxLeft2:
               Low = Partition1 + 1
            elif MinRight2 < MaxLeft1:
               High = Partition1 -1
            else:
               break
        if (len (nums1) + len (nums2)) % 2 == 1:
            return max (MaxLeft1, MaxLeft2)
        return (max (MaxLeft1, MaxLeft2) + min (MinRight1, MinRight2)) / 2
#    Runtime 87 ms
#    Beats 30.07% of users with Python3
#    Memory 16.98 MB
#    Beats 55.47% of users with Python3
#    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
#            A,B=nums1,nums2
#            if len(A)>len(B):
#                A,B=B,A
#            lenA,lenB=len(A),len(B)
#            total=lenA+lenB
#            half=total//2
#
#            l,r=0,lenA-1
#
#            while True:
#                i=(l+r)//2
#                j=half-i-2
#                Aleft=A[i] if i>=0 else float("-inf")
#                Aright=A[i+1] if i+1<lenA else float("inf")
#                Bleft=B[j] if j>=0 else float("-inf")
#                Bright=B[j+1] if j+1<lenB else float("inf")
#
#                if Aleft<=Bright and Bleft<=Aright:
#                    if total%2:
#                        return min(Aright,Bright)
#                    else:
#                        return 0.5*(max(Aleft,Bleft)+min(Aright,Bright))
#                elif Aleft>Bright:
#                    r=i-1
#                else:
#                    l=i+1

'''
Example 1:

Input: nums1 = [1,3], nums2 = [2]
Output: 2.00000
Explanation: merged array = [1,2,3] and median is 2.
Example 2:

Input: nums1 = [1,2], nums2 = [3,4]
Output: 2.50000
Explanation: merged array = [1,2,3,4] and median is (2 + 3) / 2 = 2.5.
'''
if __name__ ==  '__main__':
  List1 = [1,3]
  List2 = [2]
  List3 = [1,2]
  List4 = [3,4]
  S = Solution ();
#  print (S.findMedianSortedArrays (List1, List2));
  print (S.findMedianSortedArrays (List3, List4));
  print (S.findMedianSortedArrays (List4, List3));
#  print (S.findMedianSortedArrays ([2], []));
#  print (S.findMedianSortedArrays ([1], [2, 3]));
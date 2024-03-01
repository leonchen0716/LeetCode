from typing import List
from typing import Optional
from array import array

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
    Given a string s, find the length of the longest  substring without repeating characters.
    Runtime 47ms
    Beats 90.56% of users with Python3
    Memory 16.66 MB
    Beats 78.24% of users with Python3
    '''
    #  Runtime: 84 ms
    #  Memory Usage: 13.9 MB
    def lengthOfLongestSubstring(self, s: str) -> int:
        Record, Start, = {}, 0
        MaxSubStrLen = 0
        SubStrLen = 0
        for Index, Ch in enumerate(s):
            if Ch in Record and Record[Ch] >= Start:
                MaxSubStrLen = max(MaxSubStrLen, SubStrLen)
                Start = Record[Ch] + 1
                SubStrLen = Index - Start + 1
            else:
                SubStrLen += 1
            Record[Ch] = Index
        return max(MaxSubStrLen, SubStrLen)

    # Runtime 54 ms
    # Beats 68.24% of users with Python3
    # Memory 16.71 MB
    # Beats 48.86% of users with Python3
    def lengthOfLongestSubstring(self, s: str) -> int:
        #
        # Cannot change ot use bytes to improve memory consumption because
        # bytes doesn't support item assignmet it is a read-only array.
        #
        Record = [0] * 128
#        Record = array ('b', [0] * 128) # can use array to reduce memory cosumption.
        Left = 0
        Right = 0
        MaxLen = 0
        for Right, Ch in enumerate(s):
            if Record[ord(Ch)] >= 1:
              while Record[ord(Ch)] >= 1:
                  Record[ord(s[Left])] -= 1
                  Left += 1
            MaxLen = max (MaxLen, Right - Left + 1)
            Record[ord(Ch)] += 1
        return MaxLen
'''
Example 1:

Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.
Example 2:

Input: s = "bbbbb"
Output: 1
Explanation: The answer is "b", with the length of 1.
Example 3:

Input: s = "pwwkew"
Output: 3
Explanation: The answer is "wke", with the length of 3.
Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.
'''
if __name__ ==  '__main__':

  S = Solution ();
  print (S.lengthOfLongestSubstring ("abcabcbb"));
  print (S.lengthOfLongestSubstring ("bbbbb"));
  print (S.lengthOfLongestSubstring ("pwwkew"));
  print (S.lengthOfLongestSubstring (" "));
  print (S.lengthOfLongestSubstring (""));
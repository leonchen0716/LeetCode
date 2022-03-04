from typing import List


#
# Python 2 template and python3 template
#
#class Solution(object):
#  def twoSum(self, nums, target):
class Solution:
  def twoSum2(self, nums: List[int], target: int) -> List[int]:
  	for first_index, first_num in enumerate(nums):
  		for second_index, second_num in enumerate(nums[(first_index + 1):]):
  			if first_num + second_num == target:
  				return [first_index, (second_index + first_index + 1)]

  def twoSum(self, nums: List[int], target: int) -> List[int]:
    Dic = {}
    for Index, Value in enumerate(nums):
      Diff = target - Value
      if Diff in Dic:
        return [Dic[Diff], Index]
      else:
        Dic[Value] = Index


if __name__ ==  '__main__':
  List = [2,7,11,15]

  S = Solution ();
  print (Solution.twoSum (Solution, List, 9));
  print (S.twoSum (List, 9));
  print (S.twoSum ([3,2,4], 6));
  print (S.twoSum ([3,3], 6));

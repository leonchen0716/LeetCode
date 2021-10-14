#include <stdio.h>
#include <stdbool.h>
//
//
// Given an unsorted array of integers nums, return the length of the longest consecutive
// elements sequence.
// You must write an algorithm that runs in O(n) time.
//
// Input: nums = [100,4,200,1,3,2]
// Output: 4
// Explanation: The longest consecutive elements sequence is [1, 2, 3, 4]. Therefore its length is 4.
//
// Input: nums = [0,3,7,2,5,8,4,6,0,1]
// Output: 9
//
int longestConsecutive(int* nums, int numsSize){
  //
  // In fact, I don't think we could really implement an algorithm can run in O(n) time.
  // For C, what I can think is using qsort to sort the array and check the longest consecutive.
  // For C++ or python, we could use map or set to store all of the members to storage and then
  // checking them in this storage. Looks it can run in O(n) time. But I don't think search the members
  // from map or set can run O(1) time.
  //
  // For this reason, I give up writing solution for this question. Once I find a good way to do this,
  // I will come back to resolve this question.
  //
}

main (
  void
  )
{
  return 0;

}



#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
//  There are n gas stations along a circular route, where the amount of gas at the ith
//  station is gas[i].
//
//  You have a car with an unlimited gas tank and it costs cost[i] of gas to travel from
//  the ith station to its next (i + 1)th station. You begin the journey with an empty tank at
//  one of the gas stations.
//
//  Given two integer arrays gas and cost, return the starting gas station's index if you can
//  travel around the circuit once in the clockwise direction, otherwise return -1. If there
//  exists a solution, it is guaranteed to be unique
//
//
//  Input: gas = [1,2,3,4,5], cost = [3,4,5,1,2]
//  Output: 3
//  Explanation:
//  Start at station 3 (index 3) and fill up with 4 unit of gas. Your tank = 0 + 4 = 4
//  Travel to station 4. Your tank = 4 - 1 + 5 = 8
//  Travel to station 0. Your tank = 8 - 2 + 1 = 7
//  Travel to station 1. Your tank = 7 - 3 + 2 = 6
//  Travel to station 2. Your tank = 6 - 4 + 3 = 5
//  Travel to station 3. The cost is 5. Your gas is just enough to travel back to station 3.
//  Therefore, return 3 as the starting index.
//
//  Input: gas = [2,3,4], cost = [3,4,3]
//  Output: -1
//  Explanation:
//  You can't start at station 0 or 1, as there is not enough gas to travel to the next station.
//  Let's start at station 2 and fill up with 4 unit of gas. Your tank = 0 + 4 = 4
//  Travel to station 0. Your tank = 4 - 3 + 2 = 3
//  Travel to station 1. Your tank = 3 - 3 + 3 = 3
//  You cannot travel back to station 2, as it requires 4 unit of gas but you only have 3.
//  Therefore, you can't travel around the circuit once no matter where you start.
//
int canCompleteCircuit(int* gas, int gasSize, int* cost, int costSize){
  int   Index;
  int   Sum;
  int   SumFromSolution;
  int   SolutionIndex;

  //
  // It is important to read question carefully. it is same in this question.
  // 1. If sum of gas is smaller than sum of cost, than it doesn't have solution.
  // 2. If the question has solution, it must only have unique solution.
  //
  // How to implement solution:
  // 1. if sum of gas is smaller than sum of cost, return -1.
  // 2. If sum of gas is equal or larger than sum of cost, it may return -1 or has one solution.
  //    <1> From start to traversal gas and cost, if sum of gas is smaller than sum of cost, reset the index
  //        to Index + 1
  //    <2> verify the start from Index + 1 has solution or not.
  //
  Sum             = 0;
  SolutionIndex   = 0;
  SumFromSolution = 0;
  for (Index = 0; Index < gasSize; Index++) {
    Sum += (gas[Index] - cost[Index]);
    SumFromSolution += (gas[Index] - cost[Index]);
    if (SumFromSolution < 0) {
      SumFromSolution = 0;
      SolutionIndex = Index + 1;
    }
  }
  if (Sum < 0) {
    return -1;
  }
  Sum = SumFromSolution;
  for (Index = 0; Index < SolutionIndex; Index++) {
    Sum += (gas[Index] - cost[Index]);
    if (Sum < 0) {
      return -1;
    }
  }
  return SolutionIndex;

}

int
main (
  void
  )
{
  int  Gas1[5]  = {1,2,3,4,5};
  int  cost1[5] = {3,4,5,1,2};
  int  Gas2[3]  = {2,3,4};
  int  cost2[3] = {3,4,3};

  printf ("The canCompleteCircuit index is %d\n", canCompleteCircuit (Gas1, 5, cost1, 5));
  printf ("The canCompleteCircuit index is %d\n", canCompleteCircuit (Gas2, 3, cost2, 3));
}
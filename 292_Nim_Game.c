#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// You are playing the following Nim Game with your friend:
//
// Initially, there is a heap of stones on the table.
// You and your friend will alternate taking turns, and you go first.
// On each turn, the person whose turn it is will remove 1 to 3 stones from the heap.
// The one who removes the last stone is the winner.
// Given n, the number of stones in the heap, return true if you can win the game assuming
// both you and your friend play optimally, otherwise return false.
//
// Input: n = 4
// Output: false
// Explanation: These are the possible outcomes:
// 1. You remove 1 stone. Your friend removes 3 stones, including the last stone. Your friend wins.
// 2. You remove 2 stones. Your friend removes 2 stones, including the last stone. Your friend wins.
// 3. You remove 3 stones. Your friend removes the last stone. Your friend wins.
// In all outcomes, your friend wins.
//
// Input: n = 1
// Output: true
//
// Input: n = 2
// Output: true
//
bool canWinNim(int n){
  return n % 4;
}
// Explaination from https://leetcode.com/problems/nim-game/discuss/73861/Accepted-C-Solution-with-explanation.
// Goot explanation and this is really a boring game ^-^
// well,the code is short and the important part is the idea behind the scene.
// according the example,if there are 4 stones,no matter what u do,u will lose. so as a smart guy u
//   should leave 4 stone to yr friend. cos u can remove 3 stones at max, u'd win if there are 5~7
//   stones in the heap.
//
// how about 8 stones in the heap? after removed,5~7 stones will be left.and yr smart friend will win
// by drive u into the 4 stones situation.
//
// so u can win the game by counting the number of the stones, and make sure yr friend face the 4
// stones situation.for example when n equal 15, u remove 3 stones,and 12 is 4 multiple 3.no matter
// how many stones yr friend removed, u can make it 8, and so on~~
//
// BTW this is a boring game,u can win when the stones can not be divide by 4.
//
int
main (
  void
  )
{
  printf ("Can win the game? %d\n", canWinNim (4));
  printf ("Can win the game? %d\n", canWinNim (1));
  printf ("Can win the game? %d\n", canWinNim (2));
}




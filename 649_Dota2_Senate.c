#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// In the world of Dota2, there are two parties: the Radiant and the Dire.
//
// The Dota2 senate consists of senators coming from two parties. Now the Senate wants to decide on a change in the Dota2 game. The
// voting for this change is a round-based procedure. In each round, each senator can exercise one of the two rights:
//
// Ban one senator's right: A senator can make another senator lose all his rights in this and all the following rounds.
// Announce the victory: If this senator found the senators who still have rights to vote are all from the same party,
// he can announce the victory and decide on the change in the game.
// Given a string senate representing each senator's party belonging. The character 'R' and 'D' represent the Radiant
// party and the Dire party. Then if there are n senators, the size of the given string will be n.
//
// The round-based procedure starts from the first senator to the last senator in the given order. This procedure will
// last until the end of voting. All the senators who have lost their rights will be skipped during the procedure.
//
// Suppose every senator is smart enough and will play the best strategy for his own party. Predict which party will
// finally announce the victory and change the Dota2 game. The output should be "Radiant" or "Dire".
//
// Runtime: 4 ms
// Memory Usage: 6.6 MB
//
char * predictPartyVictory(char * senate){
  int  Len;
  int  *Radiant;
  int  *Dire;
  int  RadiantStart;
  int  RadiantEnd;
  int  DireStart;
  int  DireEnd;
  int  Index;

  Len = strlen (senate);
  Radiant = malloc (Len * sizeof (int));
  Dire    = malloc (Len * sizeof (int));
  RadiantStart = 0;
  RadiantEnd   = 0;
  DireStart    = 0;
  DireEnd      = 0;

  //
  // Using Greedy method to resolve it.
  // The best strategy is Ban the opponent who will action next.
  // Once all of the any member is banned than it loses.
  //
  for (Index = 0; Index < Len; Index++) {
    if (senate[Index] == 'R') {
      Radiant[RadiantEnd++] = Index;
    } else {
      Dire[DireEnd++] = Index;
    }
  }
  //
  // two queue for this and the queue is empty indicates all of the members are banned.
  //
  while (RadiantStart != RadiantEnd && DireStart != DireEnd) {
    if (Radiant[RadiantStart] < Dire[DireStart]) {
      DireStart++;
      Radiant[RadiantEnd++] = Radiant[RadiantStart++] + Len;
    } else {
      RadiantStart++;
      Dire[DireEnd++] = Dire[DireStart++] + Len;
    }
  }
  free (Radiant);
  free (Dire);
  return DireStart != DireEnd ? "Dire" : "Radiant";
}

//
// Example 1:
//
// Input: senate = "RD"
// Output: "Radiant"
// Explanation:
// The first senator comes from Radiant and he can just ban the next senator's right in round 1.
// And the second senator can't exercise any rights anymore since his right has been banned.
// And in round 2, the first senator can just announce the victory since he is the only guy in the senate who can vote.
//
// Example 2:
//
// Input: senate = "RDD"
// Output: "Dire"
// Explanation:
// The first senator comes from Radiant and he can just ban the next senator's right in round 1.
// And the second senator can't exercise any rights anymore since his right has been banned.
// And the third senator comes from Dire and he can ban the first senator's right in round 1.
// And in round 2, the third senator can just announce the victory since he is the only guy in the senate who can vote.
//
void
main (
  void
  )
{
  printf ("predictPartyVictory is \"%s\"\n", predictPartyVictory ("RD"));
  printf ("predictPartyVictory is \"%s\"\n", predictPartyVictory ("RDD"));
  printf ("predictPartyVictory is \"%s\"\n", predictPartyVictory ("DRRDRDRDRDDRDRDR")); // expected "Radiant"
}


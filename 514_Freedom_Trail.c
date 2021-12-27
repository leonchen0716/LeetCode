#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


#if 0
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int DfsHelper (char *ring, char *key, int Offset, int RingOffset, int RingLen, int KeyLen, int **Record) {
  int  Index;
  int  Steps;
  int  MinSteps;

  if (Offset == KeyLen) {
    return 0;
  }

  if (Record[Offset][RingOffset] != 0) {
    return Record[Offset][RingOffset];
  }

  MinSteps = INT_MAX;
  for (Index = RingOffset; Index < RingLen; Index++) {
    if (ring[Index] == key[Offset]) {
      Steps = 1 + MIN (Index - RingOffset, RingLen - (Index - RingOffset));
      Steps += DfsHelper (ring, key, Offset + 1, Index, RingLen, KeyLen, Record);
      if (MinSteps > Steps) {
        MinSteps = Steps;
      }
    }
  }
  for (Index = 0; Index < RingOffset; Index++) {
    if (ring[Index] == key[Offset]) {
      Steps = 1 + MIN (Index + (RingLen - RingOffset), RingOffset - Index);
      Steps += DfsHelper (ring, key, Offset + 1, Index, RingLen, KeyLen, Record);
      if (MinSteps > Steps) {
        MinSteps = Steps;
      }
    }
  }
  Record[Offset][RingOffset] = MinSteps;
  return MinSteps;
}

//
// In the video game Fallout 4, the quest "Road to Freedom" requires players to reach a metal
// dial called the "Freedom Trail Ring" and use the dial to spell a specific keyword to open the door.
//
// Given a string ring that represents the code engraved on the outer ring and another string key
// that represents the keyword that needs to be spelled, return the minimum number of steps to spell
// all the characters in the keyword.
//
// Initially, the first character of the ring is aligned at the "12:00" direction. You should spell
// all the characters in key one by one by rotating ring clockwise or anticlockwise to make each character
// of the string key aligned at the "12:00" direction and then by pressing the center button.
//
// At the stage of rotating the ring to spell the key character key[i]:
//
// You can rotate the ring clockwise or anticlockwise by one place, which counts as one step. The
// final purpose of the rotation is to align one of ring's characters at the "12:00" direction,
// where this character must equal key[i].
// If the character key[i] has been aligned at the "12:00" direction, press the center button to
// spell, which also counts as one step. After the pressing, you could begin to spell the next character
// in the key (next stage). Otherwise, you have finished all the spelling.
//
// Runtime: 16 ms
// Memory Usage: 11.7 MB
//
int findRotateSteps(char * ring, char * key){
  int  KeyLen;
  int  RingLen;
  int  Index;
  int  **Record;
  int  Result;

  //
  // DFS + memorization to resolve this problem.
  //
  KeyLen  = strlen (key);
  RingLen = strlen (ring);
  Record = malloc (KeyLen * sizeof (int*));
  for (Index = 0; Index < KeyLen; Index++) {
    Record[Index] = calloc (RingLen, sizeof (int));
  }
  Result =  DfsHelper (ring, key, 0, 0, RingLen, KeyLen, Record);
  for (Index = 0; Index < KeyLen; Index++) {
    free (Record[Index]);
  }
  free (Record);
  return Result;
}
#endif

#if 1
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int DfsHelper (char *ring, char *key, int Offset, int RingOffset, int RingLen, int KeyLen, int **Record) {
  char NewRing[101];
  int  Index;
  int  Steps;
  int  MinSteps;

  if (Offset == KeyLen) {
    return 0;
  }

  if (Record[Offset][RingOffset] != 0) {
    return Record[Offset][RingOffset];
  }

  MinSteps = INT_MAX;
  for (Index = 0; Index < RingLen; Index++) {
    if (ring[Index] == key[Offset]) {
      memcpy (NewRing,                   ring + Index, RingLen - Index);
      memcpy (NewRing + RingLen - Index, ring,         Index          );
      NewRing[RingLen] = 0;
      Steps = 1 + MIN (Index, RingLen - Index);
      Steps += DfsHelper (NewRing, key, Offset + 1, (RingOffset + Index) % RingLen, RingLen, KeyLen, Record);
      if (MinSteps > Steps) {
        MinSteps = Steps;
      }
    }
  }
  Record[Offset][RingOffset] = MinSteps;
  return MinSteps;
}

//
// In the video game Fallout 4, the quest "Road to Freedom" requires players to reach a metal
// dial called the "Freedom Trail Ring" and use the dial to spell a specific keyword to open the door.
//
// Given a string ring that represents the code engraved on the outer ring and another string key
// that represents the keyword that needs to be spelled, return the minimum number of steps to spell
// all the characters in the keyword.
//
// Initially, the first character of the ring is aligned at the "12:00" direction. You should spell
// all the characters in key one by one by rotating ring clockwise or anticlockwise to make each character
// of the string key aligned at the "12:00" direction and then by pressing the center button.
//
// At the stage of rotating the ring to spell the key character key[i]:
//
// You can rotate the ring clockwise or anticlockwise by one place, which counts as one step. The
// final purpose of the rotation is to align one of ring's characters at the "12:00" direction,
// where this character must equal key[i].
// If the character key[i] has been aligned at the "12:00" direction, press the center button to
// spell, which also counts as one step. After the pressing, you could begin to spell the next character
// in the key (next stage). Otherwise, you have finished all the spelling.
//
// Runtime: 12 ms
// Memory Usage: 12 MB
//
int findRotateSteps(char * ring, char * key){
  int  KeyLen;
  int  RingLen;
  int  Index;
  int  **Record;
  int  Result;

  //
  // DFS + memorization to resolve this problem.
  //
  KeyLen  = strlen (key);
  RingLen = strlen (ring);
  Record = malloc (KeyLen * sizeof (int*));
  for (Index = 0; Index < KeyLen; Index++) {
    Record[Index] = calloc (RingLen, sizeof (int));
  }
  Result =  DfsHelper (ring, key, 0, 0, RingLen, KeyLen, Record);
  for (Index = 0; Index < KeyLen; Index++) {
    free (Record[Index]);
  }
  free (Record);
  return Result;
}
#endif

//
// Example 1:
//
//
// Input: ring = "godding", key = "gd"
// Output: 4
// Explanation:
// For the first key character 'g', since it is already in place, we just need 1 step to spell this character.
// For the second key character 'd', we need to rotate the ring "godding" anticlockwise by two steps to make it become "ddinggo".
// Also, we need 1 more step for spelling.
// So the final output is 4.
// Example 2:
//
// Input: ring = "godding", key = "godding"
// Output: 13
//
void
main (
  void
  )
{
  printf ("findRotateSteps is %d\n", findRotateSteps ("godding", "gd"));
  printf ("findRotateSteps is %d\n", findRotateSteps ("godding", "godding"));
  printf ("findRotateSteps is %d\n", findRotateSteps ("ababcab", "acbaacba")); // expected 17
}



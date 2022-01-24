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
typedef struct {
  int            Id;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


bool AddValue (int Value) {
  HASH_DATA *Data;
  Data = FindValue(Value);
  if(FindValue(Value) != NULL){
    return false;
  }
  Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(t, Id, Data);
  return true;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

//
// Alice has n candies, where the ith candy is of type candyType[i]. Alice noticed that she started to
// gain weight, so she visited a doctor.
//
// The doctor advised Alice to only eat n / 2 of the candies she has (n is always even). Alice likes
// her candies very much, and she wants to eat the maximum number of different types of candies while
// still following the doctor's advice.
//
// Given the integer array candyType of length n, return the maximum number of different types of candies
// she can eat if she only eats n / 2 of them.
//
// Runtime: 576 ms
// Memory Usage: 72.8 MB
//
int distributeCandies(int* candyType, int candyTypeSize){
  int  Types;
  int  Index;

  //
  // What suprised me is the performance is bad (compared with all submissions).
  // Is possible change to use bucket sort not hash table?
  //
  t     = NULL;
  Types = 0;
  for (Index = 0; Index < candyTypeSize; Index++) {
    if (AddValue (candyType[Index])) {
      Types++;
    }
  }
  FreeHash ();

  return Types <= candyTypeSize / 2 ? Types : candyTypeSize / 2;
}
#endif

//
// Alice has n candies, where the ith candy is of type candyType[i]. Alice noticed that she started to
// gain weight, so she visited a doctor.
//
// The doctor advised Alice to only eat n / 2 of the candies she has (n is always even). Alice likes
// her candies very much, and she wants to eat the maximum number of different types of candies while
// still following the doctor's advice.
//
// Given the integer array candyType of length n, return the maximum number of different types of candies
// she can eat if she only eats n / 2 of them.
//
// Runtime: 120 ms
// Memory Usage: 9.9 MB
//
int distributeCandies(int* candyType, int candyTypeSize){
  unsigned int  Looksup[3126] = {0};
  unsigned int  _Looksup[3126] = {0};
  int  Types;
  int  Index;
  int  Offset;
  int  Bits;
  int  Value;

  //
  // Using Bucket sort + store by bit is better....
  //
  Types = 0;
  for (Index = 0; Index < candyTypeSize; Index++) {
    Value = candyType[Index];
    if (Value >= 0) {
      Offset = Value / 32;
      Bits   = Value % 32;
      if ((Looksup[Offset] & (1u << Bits)) == 0) {
        Types++;
      }
      Looksup[Offset] |= (1u << Bits);
    } else {
      Value = -Value;
      Offset = Value / 32;
      Bits   = Value % 32;
      if ((_Looksup[Offset] & (1u << Bits)) == 0) {
        Types++;
      }
      _Looksup[Offset] |= (1u << Bits);
    }
  }

  return Types <= candyTypeSize / 2 ? Types : candyTypeSize / 2;
}

//
// Example 1:
//
// Input: candyType = [1,1,2,2,3,3]
// Output: 3
// Explanation: Alice can only eat 6 / 2 = 3 candies. Since there are only 3 types, she can eat one of each type.
// Example 2:
//
// Input: candyType = [1,1,2,3]
// Output: 2
// Explanation: Alice can only eat 4 / 2 = 2 candies. Whether she eats types [1,2], [1,3], or [2,3], she still can only eat 2 different types.
// Example 3:
//
// Input: candyType = [6,6,6,6]
// Output: 1
// Explanation: Alice can only eat 4 / 2 = 2 candies. Even though she can eat 2 candies, she only has 1 type.
//
void
main (
  void
  )
{
  int Nums1[6] = {1,1,2,2,3,3};
  int Nums2[4] = {1,1,2,3};
  int Nums3[4] = {6,6,6,6};

  printf ("distributeCandies is %d\n",  distributeCandies (Nums1, 6));
  printf ("distributeCandies is %d\n",  distributeCandies (Nums2, 4));
  printf ("distributeCandies is %d\n",  distributeCandies (Nums3, 4));
}




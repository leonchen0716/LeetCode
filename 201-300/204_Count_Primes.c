#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


int Record[1000000];
//
// Given an integer n, return the number of prime numbers that are strictly less than n.
// Time Limit Exceeded
int countPrimes(int n){
#if 0
  int  Index;
  int  Index2;
  int  Count;
  int  Found;
  int  Sqrt;

  Count = 0;
  Sqrt = 1;
  for (Index = 2; Index < n; Index++) {
    if (Sqrt * Sqrt < Index) {
      Sqrt++;
    }
    Found = false;
    for (Index2 = 0; Index2 < Count; Index2++) {
      if (Record[Index2] > Sqrt) {
        break;
      }
      if (Index % Record[Index2] == 0) {
        Found = true;
        break;
      }
    }
    if (!Found) {
      Record[Count++] = Index;
    }
  }
  return Count;
#endif
#if 0
  //
  //  Runtime: 152 ms
  //  Memory Usage: 37.2 MB
  //
  int  Index;
  int  Index2;
  int  Count;
  bool  *Buffer;

  Buffer = calloc (n, sizeof(bool));
  Count = 0;
  for (Index = 2; Index < n; Index++) {
    if (Buffer[Index] == false) {
      Count++;
      for (Index2 = Index; Index2 < n; Index2 += Index) {
        Buffer[Index2] = true;
      }
    }
  }
  free (Buffer);
  return Count;
#endif
//
//  Runtime: 132 ms
//  Memory Usage: 37.2 MB
//
  int  Index;
  int  Index2;
  int  Count;
  bool  *Buffer;

  Buffer = calloc (n, sizeof(bool));

  Count = 0;
  for (Index = 2; Index * Index < n; Index++) {
    if (Buffer[Index] == false) {
      for (Index2 = Index * Index; Index2 < n; Index2 += Index) {
        Buffer[Index2] = true;
      }
    }
  }
  for (Index = 2; Index < n; Index++) {
    if (Buffer[Index] == false) {
      Count++;
    }
  }

  free (Buffer);
  return Count;
}


void
main (
  void
  )
{
  printf ("The prime count is %d\n", countPrimes (10));
  printf ("The prime count is %d\n", countPrimes (2));
  printf ("The prime count is %d\n", countPrimes (15));
  printf ("The prime count is %d\n", countPrimes (1000000));
  printf ("The prime count is %d\n", countPrimes (5000000));
}
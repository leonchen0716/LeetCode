#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
//
//
// A super ugly number is a positive integer whose prime factors are in the array primes.
//
// Given an integer n and an array of integers primes, return the nth super ugly number.
//
// The nth super ugly number is guaranteed to fit in a 32-bit signed integer.
//
// Input: n = 12, primes = [2,7,13,19]
// Output: 32
// Explanation: [1,2,4,7,8,13,14,16,19,26,28,32] is the sequence of the first 12 super ugly numbers given primes = [2,7,13,19].
//
// Input: n = 1, primes = [2,3,5]
// Output: 1
// Explanation: 1 has no prime factors, therefore all of its prime factors are in the array primes = [2,3,5].
//
// Runtime: 1612 ms
// Memory Usage: 15.9 MB
//
#if 0
int nthSuperUglyNumber(int n, int* primes, int primesSize){
 long long  *Results;
 int        *IndexRecord;
 long long  *Factors;
 int MinIndex;
 int Index;
 int Count;
 int Result;

 Results     = (long long *)malloc (n * sizeof (long long));
 IndexRecord = (int *)calloc (primesSize, sizeof (int));
 Factors     = (long long *)malloc (primesSize * sizeof (long long));

 for (Index = 0; Index < primesSize; Index++) {
   Factors[Index] = primes[Index];
 }

 Results[0] = 1;
 Count = 1;
 while (Count < n) {
   MinIndex = 0;
   for (Index = 1; Index < primesSize; Index++) {
     if (Factors[MinIndex] > Factors[Index]) {
       MinIndex = Index;
     }
   }
   if (Results[Count - 1] != Factors[MinIndex]) {
     Results[Count++] = Factors[MinIndex];
   }
   Factors[MinIndex] = primes[MinIndex] * Results[++IndexRecord[MinIndex]];
 }

 Result = Results[n - 1];
 free (Results);
 free (IndexRecord);
 free (Factors);
 return  Result;
}
#endif
//
// Runtime: 288 ms
// Memory Usage: 16.2 MB
//
int nthSuperUglyNumber(int n, int* primes, int primesSize){
 long long  *Results;
 int        *IndexRecord;
 long long  *Factors;
 int Min;
 int Index;
 int Count;
 int Result;

 //
 // Same idea with 264_Ugly_Number_II.c
 //
 Results     = (long long *)malloc (n * sizeof (long long));
 IndexRecord = (int *)calloc (primesSize, sizeof (int));
 Factors     = (long long *)malloc (primesSize * sizeof (long long));

 for (Index = 0; Index < primesSize; Index++) {
   Factors[Index] = primes[Index];
 }

 Results[0] = 1;
 Count = 1;
 while (Count < n) {
   Min = Factors[0];
   for (Index = 1; Index < primesSize; Index++) {
     if (Min > Factors[Index]) {
       Min = Factors[Index];
     }
   }
   Results[Count++] = Min;
   for (Index = 0; Index < primesSize; Index++) {
     if (Min == Factors[Index]) {
       Factors[Index] = primes[Index] * Results[++IndexRecord[Index]];
     }
   }
 }

 Result = Results[n - 1];
 free (Results);
 free (IndexRecord);
 free (Factors);
 return  Result;
}

void
main (
  void
  )
{
  int  Primes1[4] = {2,7,13,19};
  int  Primes2[3] = {2,3,5};

  printf ("The result is %d\n", nthSuperUglyNumber (12, Primes1, 4));
  printf ("The result is %d\n", nthSuperUglyNumber (1, Primes2, 3));
}





#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


//void MyPermute(int n, int k, bool *Flags, char *Buffer, char *ReturnBuffer, int UsedItems, int *Count){
//  int Index;
//
//  if (UsedItems == n) {
//    (*Count)++;
//    if (*Count == k) {
//      memcpy (ReturnBuffer, Buffer, UsedItems * sizeof (char));
//    }
//    return;
//  }
//
//  for (Index = 0; Index < n; Index++) {
//    if (Flags[Index] || *Count >= k) {
//      continue;
//    }
//    Buffer[UsedItems] = (char)(Index + '1');
//    Flags[Index] = true;
//    MyPermute (n, k, Flags, Buffer, ReturnBuffer, UsedItems + 1, Count);
//    Flags[Index] = false;
//  }
//}
//
////
//// The set [1, 2, 3, ..., n] contains a total of n! unique permutations.
////
//// By listing and labeling all of the permutations in order, we get the following sequence for n = 3:
////
//// "123"
//// "132"
//// "213"
//// "231"
//// "312"
//// "321"
//// Given n and k, return the kth permutation sequence.
////
//// Input: n = 3, k = 3
//// Output: "213"
////
////
//// Using recursion method to get the item isn't a good idea. it spend about 280 ms.
//// most of solution only spend 0 ms. Need check why.
//// I think it can use for loop to implemnt it.
////
//char * getPermutation(int n, int k){
//  char     *Buffer;
//  char     *ReturnBuffer;
//  bool     *Flags;
//  int      Count;
//
//  Buffer = (char *)malloc (n * sizeof (char));
//  ReturnBuffer = (char *)calloc (n + 1, sizeof (char));
//  Flags = (bool *)calloc (n, sizeof (bool));
//
//  Count = 0;
//  MyPermute (n, k, Flags, Buffer, ReturnBuffer, 0, &Count);
//  free (Buffer);
//  free (Flags);
//  return ReturnBuffer;
//}

//
// My for loop solution.
//
char * getPermutation(int n, int k){
  char     *ReturnBuffer;
  bool     *Flags;
  int      ValidCount;
  int      PickIndex;
  int      CIndex;
  int      Base;
  int      Index;


  ReturnBuffer = (char *)calloc (n + 1, sizeof (char));
  Flags = (bool *)calloc (n, sizeof (bool));
  Base = 1;
  k -= 1;   // count from 1 so decrease 1

  //
  // calculate base. Start from n!
  //
  for (Index = 1; Index < n ; Index++) {
    Base *= Index;
  }

  ValidCount = 0;
  for (Index = 0; Index < n - 1; Index++) {
    PickIndex = k / Base;
    k %= Base;
    Base /= (n - Index - 1);
    ValidCount = 0;
    for (CIndex = 0; CIndex < n; CIndex++) {
      if (!Flags[CIndex]){
        if (ValidCount == PickIndex) {
          ReturnBuffer[Index] = CIndex;
          Flags[CIndex] = true;
          break;
        }
        ValidCount++;
      }
    }
  }
  //
  // handle last one to prvent from / 0.
  //
  for (CIndex = 0; CIndex < n; CIndex++) {
    if (!Flags[CIndex]) {
      ReturnBuffer[n - 1] = CIndex;
    }
  }

  //
  // convert number to character.
  //
  for (CIndex = 0; CIndex < n; CIndex++) {
    ReturnBuffer[CIndex] += '1';
  }
  free (Flags);
  return ReturnBuffer;
}


//
// for loop solution from leetcode. need check how to use this method.
//
//char ret[10] = {0};
//int numbers[9] = {0};
//
//char * getPermutation(int n, int k){
//    int i, j;
//
//    for (i = 0; i < 9; i++) ret[i] = numbers[i] = 0;
//    for (i = 0; i < n; i++) numbers[i] = i + 1;
//
//    int prod = 1;
//    for (i = n; i >= 1; i--) prod *= i;
//
//    int pick_idx, number_valid_count;
//    int k0 = k - 1; // NOTE: k is counted from one.
//
//    for (i = 0; i < n; i++) {
//        prod /= n - i;
//        pick_idx = k0 / prod;
//        k0 = k0 % prod;
//
//        number_valid_count = 0;
//        for (j = 0; j < n; j++) {
//            if (numbers[j]) {
//                if (number_valid_count == pick_idx) break;
//                number_valid_count += 1;
//            }
//        }
//        ret[i] = numbers[j] + '0';
//
//        numbers[j] = 0;
//    }
//
//    return ret;
//}


// The approach here was to start from the solution for "Next Permutation" and then work towards optimizing it for "k" iterations.
//
// "Next Permutation" done 'k' times would give a brute force solution running into several mS. But we can attempt to leapfrog
// this iteration sequence. Because every (factorial(j) - 1) iterations, last 'j' locations of the string lines up in a descending
// order. This was a valuable entry point to reach the below submitted more optimized code.
//
//char* getPermutation(int n, int k)
//{
//    //               1  2  3  4   5    6    7     8      9
//    int fact[] = {0, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880 };
//    char *ch = malloc(sizeof(char) * (n + 1));
//    int i, j, num; // account for the first permutation
//    int v;
//
//    /* Trust but verify */
//    if (!ch)
//        return NULL;
//
//    /* Create the array */
//    for (i = 0; i < n; ++i)
//        ch[i] = '1' + i;
//    ch[i] = 0; // NULL terminate
//
//    /* Loop the required number of iterations are done */
//    for (num = k - 1; num; num -= (fact[j] * v))
//    {
//        char ct;
//
//        /* Find the largest number whose factorial is less than num */
//        for(j = 9; fact[j] > num; --j);
//
//        /* The below two step transformation is equal to (j! * v)
//           iterations of calculating next permutation:
//           1. All the elements from offset "(n - 1) - j" to "(n - 1) - j + v - 1"
//              will shift by one to the right.
//           2. And the value at offset "(n - 1) - j" would be replaced with the
//              character from "(n - 1) - j + v"
//        */
//        v = num / fact[j];
//        ct = ch[(n - 1) - j + v];
//        for (i = (n - 1) - j + v; i > (n - 1) - j; --i)
//            ch[i] = ch[i - 1];
//        ch[i] = ct;
//    }
//
//    /* Return the permutation */
//    return ch;
//}


main (
  void
  )
{
  printf ("%s\n", getPermutation (3, 3));
  printf ("%s\n", getPermutation (4, 9));
  printf ("%s\n", getPermutation (3, 1));
  printf ("%s\n", getPermutation (3, 2));
}
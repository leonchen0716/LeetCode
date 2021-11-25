#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
//Given a string array words, return the maximum value of length(word[i]) * length(word[j])
//where the two words do not share common letters. If no such two words exist, return 0.
//
// Input: words = ["abcw","baz","foo","bar","xtfn","abcdef"]
// Output: 16
// Explanation: The two words can be "abcw", "xtfn".
//
// Input: words = ["a","ab","abc","d","cd","bcd","abcd"]
// Output: 4
// Explanation: The two words can be "ab", "cd".
//
// Input: words = ["a","aa","aaa","aaaa"]
// Output: 0
// Explanation: No such pair of words.
//
// Runtime: 35 ms
// Memory Usage: 7.9 MB
//
int maxProduct(char ** words, int wordsSize){
  int  *BitSets;
  int  *Lengths;
  int  Index;
  int  Index2;
  char *Word;
  int  Max;

  //
  // Using bit mask to check if any character is same in
  // the two words.
  //
  BitSets = (int *)calloc (wordsSize, sizeof (int));
  Lengths = (int *)calloc (wordsSize, sizeof (int));
  Max = 0;
  for (Index = 0; Index < wordsSize; Index++) {
    Word = words[Index];
    for (Index2 = 0; Word[Index2] != 0; Index2++) {
      BitSets[Index] |= 1 << (Word[Index2] - 'a');
    }
    Lengths[Index] = Index2;

    for (Index2 = 0; Index2 < Index; Index2++) {
      if (BitSets[Index] & BitSets[Index2]) {
        continue;
      }
      if (Max < Lengths[Index] * Lengths[Index2]) {
        Max = Lengths[Index] * Lengths[Index2];
      }
    }
  }
  free (BitSets);
  free (Lengths);
  return Max;

}


int
main (
  void
  )
{

  char *Strs1[6] = {"abcw","baz","foo","bar","xtfn","abcdef"};
  char *Strs2[7] = {"a","ab","abc","d","cd","bcd","abcd"};
  char *Strs3[4] = {"a","aa","aaa","aaaa"};

  printf ("The result is %d\n", maxProduct (Strs1, 6));
  printf ("The result is %d\n", maxProduct (Strs2, 7));
  printf ("The result is %d\n", maxProduct (Strs3, 4));
}




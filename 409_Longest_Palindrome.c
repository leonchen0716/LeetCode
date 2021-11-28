#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"
//
// Given a string s which consists of lowercase or uppercase letters,
// return the length of the longest palindrome that can be built with
// those letters.
//
// Letters are case sensitive, for example, "Aa" is not considered a
// palindrome here.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int longestPalindrome(char * s){
  int  Record[128];
  int  Index;
  int  Count;
  bool Odd;

  for (Index = 'A'; Index <= 'Z'; Index++) {
    Record[Index] = 0;
  }
  for (Index = 'a'; Index <= 'z'; Index++) {
    Record[Index] = 0;
  }
  while (*s != 0) {
   Record[*s]++;
   s++;
  }
  Count = 0;
  Odd   = false;
  for (Index = 'A'; Index <= 'Z'; Index++) {
    if (!Odd && Record[Index] % 2 != 0) {
      Odd = true;
    }
    Count += (Record[Index] / 2) * 2;
  }
  for (Index = 'a'; Index <= 'z'; Index++) {
    if (!Odd && Record[Index] % 2 != 0) {
      Odd = true;
    }
    Count += (Record[Index] / 2) * 2;
  }
  if (Odd) {
    Count++;
  }
  return Count;
}
//
// Example 1:
//
// Input: s = "abccccdd"
// Output: 7
// Explanation:
// One longest palindrome that can be built is "dccaccd", whose length is 7.
// Example 2:
//
// Input: s = "a"
// Output: 1
// Example 3:
//
// Input: s = "bb"
// Output: 2
//
void
main (
  void
  )
{
  printf ("longestPalindrome is %d\n", longestPalindrome ("abccccdd"));
  printf ("longestPalindrome is %d\n", longestPalindrome ("a"));
  printf ("longestPalindrome is %d\n", longestPalindrome ("bb"));
  printf ("longestPalindrome is %d\n", longestPalindrome ("civilwartestingwhetherthatnaptionoranynartionsoconceivedandsodedicatedcanlongendureWeareqmetonagreatbattlefiemldoftzhatwarWehavecometodedicpateaportionofthatfieldasafinalrestingplaceforthosewhoheregavetheirlivesthatthatnationmightliveItisaltogetherfangandproperthatweshoulddothisButinalargersensewecannotdedicatewecannotconsecratewecannothallowthisgroundThebravelmenlivinganddeadwhostruggledherehaveconsecrateditfaraboveourpoorponwertoaddordetractTgheworldadswfilllittlenotlenorlongrememberwhatwesayherebutitcanneverforgetwhattheydidhereItisforusthelivingrathertobededicatedheretotheulnfinishedworkwhichtheywhofoughtherehavethusfarsonoblyadvancedItisratherforustobeherededicatedtothegreattdafskremainingbeforeusthatfromthesehonoreddeadwetakeincreaseddevotiontothatcauseforwhichtheygavethelastpfullmeasureofdevotionthatweherehighlyresolvethatthesedeadshallnothavediedinvainthatthisnationunsderGodshallhaveanewbirthoffreedomandthatgovernmentofthepeoplebythepeopleforthepeopleshallnotperishfromtheearth"));
}
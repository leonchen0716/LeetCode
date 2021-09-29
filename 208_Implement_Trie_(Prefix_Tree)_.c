#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct  _Trie   Trie;

struct  _Trie {
  bool  EndofWord;
  Trie  *trie[26];
};


Trie* trieCreate() {

  Trie     *trie;

  trie = calloc (1, sizeof (Trie));
  return trie;

}

void trieInsert(Trie* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      obj->trie[*word - 'a'] = calloc (1, sizeof (Trie));
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  obj->EndofWord = true;
}

bool trieSearch(Trie* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      return false;
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  return obj->EndofWord;
}

bool trieStartsWith(Trie* obj, char * prefix) {

  while (*prefix != 0) {
    if (obj->trie[*prefix - 'a'] == NULL) {
      return false;
    }
    obj = obj->trie[*prefix - 'a'];
    prefix++;
  }
  return true;
}

void trieFree(Trie* obj) {
  int    Index;

  for (Index = 0; Index < 26; Index++) {
    if (obj->trie[Index] != NULL) {
      trieFree (obj->trie[Index]);
    }
  }
  free (obj);
}

//
// A trie (pronounced as "try") or prefix tree is a tree data structure used to efficiently store and
// retrieve keys in a dataset of strings. There are various applications of this data structure, such
// as autocomplete and spellchecker.
//
// Implement the Trie class:
//
// Trie() Initializes the trie object.
// void insert(String word) Inserts the string word into the trie.
// boolean search(String word) Returns true if the string word is in the trie (i.e., was inserted before),
// and false otherwise.
// boolean startsWith(String prefix) Returns true if there is a previously inserted string word that has
// the prefix prefix, and false otherwise.
//
// Input
// ["Trie", "insert", "search", "search", "startsWith", "insert", "search"]
// [[], ["apple"], ["apple"], ["app"], ["app"], ["app"], ["app"]]
// Output
// [null, null, true, false, true, null, true]
//
// Explanation
// Trie trie = new Trie();
// trie.insert("apple");
// trie.search("apple");   // return True
// trie.search("app");     // return False
// trie.startsWith("app"); // return True
// trie.insert("app");
// trie.search("app");     // return True
//
// Runtime: 56 ms
// Memory Usage: 39.5 MB
//
void
main (
  void
  )
{
  Trie    *trie;

  trie = trieCreate ();
  trieInsert (trie, "apple");
  printf ("Found ? %d\n", trieSearch (trie, "apple"));
  printf ("Found ? %d\n", trieSearch (trie, "app"));
  printf ("Found ? %d\n", trieStartsWith (trie, "app"));
  trieInsert (trie, "app");
  printf ("Found ? %d\n", trieSearch (trie, "app"));
  trieFree (trie);
}
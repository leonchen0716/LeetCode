#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct  _WordDictionary   WordDictionary;

struct _WordDictionary {
  bool            EndofWord;
  WordDictionary  *trie[26];
};




WordDictionary* wordDictionaryCreate() {

  WordDictionary     *trie;

  trie = calloc (1, sizeof (WordDictionary));
  return trie;
}

void wordDictionaryAddWord(WordDictionary* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      obj->trie[*word - 'a'] = calloc (1, sizeof (WordDictionary));
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  obj->EndofWord = true;
}

bool wordDictionarySearch(WordDictionary* obj, char * word) {
  char   Index;
	if (*word == 0) {
    return obj->EndofWord;
	}
	if (*word == '.') {
    for (Index = 0; Index < 26; Index++) {
      if (obj->trie[Index] != NULL) {
        if (wordDictionarySearch (obj->trie[Index], word + 1)) {
          return true;
        }
      }
    }
	} else {
    if (obj->trie[*word - 'a'] == NULL) {
      return false;
    }
    return wordDictionarySearch (obj->trie[*word - 'a'], word + 1);
	}
  return false;
}
//
// Design a data structure that supports adding new words and finding if a string matches any previously added string.
//
// Implement the WordDictionary class:
//
// WordDictionary() Initializes the object.
// void addWord(word) Adds word to the data structure, it can be matched later.
// bool search(word) Returns true if there is any string in the data structure that matches word or false otherwise.
// word may contain dots '.' where dots can be matched with any letter.
//
void wordDictionaryFree(WordDictionary* obj) {
  int    Index;

  for (Index = 0; Index < 26; Index++) {
    if (obj->trie[Index] != NULL) {
      wordDictionaryFree (obj->trie[Index]);
    }
  }
  free (obj);
}
  //
  // Input
  // ["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
  // [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
  // Output
  // [null,null,null,null,false,true,true,true]
  //
  // Explanation
  // WordDictionary wordDictionary = new WordDictionary();
  // wordDictionary.addWord("bad");
  // wordDictionary.addWord("dad");
  // wordDictionary.addWord("mad");
  // wordDictionary.search("pad"); // return False
  // wordDictionary.search("bad"); // return True
  // wordDictionary.search(".ad"); // return True
  // wordDictionary.search("b.."); // return True
  //
  // Runtime: 75 ms
  // Memory Usage: 36.1 MB
  //

void
main (
  void
  )
{
  WordDictionary    *trie;

  //
  // Input
  // ["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
  // [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
  // Output
  // [null,null,null,null,false,true,true,true]
  //
  // Explanation
  // WordDictionary wordDictionary = new WordDictionary();
  // wordDictionary.addWord("bad");
  // wordDictionary.addWord("dad");
  // wordDictionary.addWord("mad");
  // wordDictionary.search("pad"); // return False
  // wordDictionary.search("bad"); // return True
  // wordDictionary.search(".ad"); // return True
  // wordDictionary.search("b.."); // return True
  //
  trie = wordDictionaryCreate ();
  wordDictionaryAddWord (trie, "bad");
  wordDictionaryAddWord (trie, "dad");
  wordDictionaryAddWord (trie, "mad");
  printf ("Found ? %d\n", wordDictionarySearch (trie, "pad"));
  printf ("Found ? %d\n", wordDictionarySearch (trie, "bad"));
  printf ("Found ? %d\n", wordDictionarySearch (trie, ".ad"));
  printf ("Found ? %d\n", wordDictionarySearch (trie, "b.."));
  printf ("Found ? %d\n", wordDictionarySearch (trie, ".ap"));
  printf ("Found ? %d\n", wordDictionarySearch (trie, ".ad."));
  printf ("Found ? %d\n", wordDictionarySearch (trie, "badd"));
}
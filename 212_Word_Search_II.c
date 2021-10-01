#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

PrintTwoDimensionalArray (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

#define UP       0
#define LEFT     1
#define DOWN     2
#define RIGHT    3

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

void trieRemove(Trie* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      return;
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  obj->EndofWord = false;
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


void SearchHelper (char** board, int boardSize, int boardColSize, bool **Record, Trie *trie, int Row, int Col, char *Str, int Len, char  **ReturnWords, int* returnSize) {

  int  Index;
  int  MovedRow;
  int  MovedCol;

  Str[Len] = board[Row][Col];
  Str[Len + 1] = 0;
  if (!trieStartsWith (trie, Str)) {
    return;
  }
  if (trieSearch (trie, Str)) {
    ReturnWords[*returnSize] = malloc (12);
    strcpy (ReturnWords[*returnSize], Str);
    (*returnSize)++;
    trieRemove (trie, Str);
  }
  for (Index = 0; Index <= RIGHT; Index++) {
    MovedRow = Row;
    MovedCol = Col;
    if (Index == UP) {
       MovedRow = Row + 1;
    } else if (Index == LEFT) {
       MovedCol = Col - 1;
    }else if (Index == DOWN) {
      MovedRow = Row - 1;
    } else {
      MovedCol = Col + 1;
    }
    if (MovedRow >= boardSize || MovedRow < 0 ||
        MovedCol >= boardColSize || MovedCol < 0 ||
        Record[MovedRow][MovedCol] != 0) {
      continue;
    }

//    printf ("Character %c, Enter Board[%d][%d]\n", *word, MovedRow, MovedCol);
    Record[MovedRow][MovedCol] = 1;
    SearchHelper (board, boardSize, boardColSize, Record, trie, MovedRow, MovedCol, Str, Len + 1, ReturnWords, returnSize);
    Record[MovedRow][MovedCol] = 0;
  }
}

//
// Given an m x n grid of characters board and a string word, return true if word exists in the grid.
//
// The word can be constructed from letters of sequentially adjacent cells, where adjacent cells are
// horizontally or vertically neighboring. The same letter cell may not be used more than once.
//
// Input: board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
// Output: true
//
// can find ABCCED in this two-dimensional array.
//
void Search(char** board, int boardSize, int* boardColSize, Trie *trie, bool **Record, char *Str, int Len, char  **ReturnWords, int* returnSize){
  int  Index;
  int  Row;
  int  Col;


  for (Row = 0; Row < boardSize; Row++) {
    for (Col = 0; Col < *boardColSize; Col++) {
      Record[Row][Col] = 1;
      SearchHelper (board, boardSize, *boardColSize, Record, trie, Row, Col, Str, Len, ReturnWords, returnSize);
      Record[Row][Col] = 0;
    }
  }
}

//
// Given an m x n board of characters and a list of strings words, return all words on the board.
//
// Each word must be constructed from letters of sequentially adjacent cells, where adjacent cells
// are horizontally or vertically neighboring. The same letter cell may not be used more than once in a word.
//
// Input: board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]], words = ["oath","pea","eat","rain"]
// Output: ["eat","oath"]
//
// Runtime: 1524 ms
// Memory Usage: 6.2 MB
//
// Although the test result is passed but it spends too much time.
// check other solution in Leetcode, the better solution is using TRIE to reduce duplicated search.
//
// First version TRIE method. Enhance from 1524 ms to 636 ms. still can reduce unnecessary parsing.
// Runtime: 636 ms
// Memory Usage: 6.4 MB
//

char ** findWords(char** board, int boardSize, int* boardColSize, char ** words, int wordsSize, int* returnSize){
  char  **ReturnWords;
  bool  **Record;
  int   Index;
  Trie  *trie;
  char  Str[12];


  *returnSize = 0;
  ReturnWords = (char **)malloc (wordsSize * sizeof (char *));
  Record = calloc (boardSize, sizeof (bool *));
  for (Index = 0; Index < boardSize; Index++) {
    Record[Index] = calloc (*boardColSize, sizeof (bool));
  }
  trie = trieCreate ();
  for (Index = 0; Index < wordsSize; Index++) {
    trieInsert (trie, words[Index]);
  }
  Str[0] = 0;
  Search (board, boardSize, boardColSize, trie, Record, Str, 0, ReturnWords, returnSize);

  for (Index = 0; Index < boardSize; Index++) {
    free (Record[Index]);
  }
  free (Record);
  if (*returnSize == 0) {
    return NULL;
  }
  return ReturnWords;
}
//
// Copy Solution from leet code to study.
// 1. reduce unnecesarry TRIE search
// 2. To Achive this, store the whole string at the TRIE node
// 3. Set the string stroed in TRIE node to NULL once we find it.
// 108ms
#if 0
#define ALPHABET    26
struct word{
    struct word *children[ALPHABET];
    char *completeWord;
    int count;
};
typedef struct word trie;

/* allocate and initilize the trie */
trie *createTrieNode() {
    trie *newNode = malloc(sizeof(trie));
    for(int i = 0; i < ALPHABET; i++)
        newNode->children[i] = NULL;

    newNode->count = 0;
    newNode->completeWord = NULL;
    return newNode;
}

void addWordToTrie(trie *obj, char *word) {
    int index;
    for(int i = 0; word[i]; i++) {
        index = word[i] - 'a';
        if(!obj->children[index]) {
            obj->children[index] = createTrieNode();
            obj->count ++;
        }
        obj = obj->children[index];
    }
    obj->completeWord = malloc(strlen(word) + 1);
    strcpy(obj->completeWord, word);
}

void backtrack(char **board, int boardSize, int boardColSize, int r, int c, trie *parent, char **result, int *returnSize) {
    int letter = board[r][c] - 'a';
    trie *cur = parent->children[letter];

    // check if this node completed the word
    if(cur->completeWord != NULL) {
        result[*returnSize] = malloc(strlen(cur->completeWord) + 1);
        strcpy(result[*returnSize], cur->completeWord);
        (*returnSize)++;
        // remove the stored result word
        free(cur->completeWord);
        cur->completeWord = NULL;
    }

    // change letter of the board to avoid revisit
    board[r][c] = '#';

    // used to explore adjacent cells
    int x[4] = {-1, 0, 1, 0};
    int y[4] = {0, 1, 0, -1};
    for(int i = 0; i < 4; i++) {
        int nr = r + x[i];
        int nc = c + y[i];
        if(nr < 0 || nc < 0 || nr >= boardSize || nc >= boardColSize)
            continue;

        if(isalpha(board[nr][nc]) && cur->children[board[nr][nc] - 'a'])
            backtrack(board, boardSize, boardColSize, nr, nc, cur, result, returnSize);
    }
    // restore the original letter
    board[r][c] = letter + 'a';

    // Remove the leaf nodes - Optimization
    if(cur->count == 0) {
        free(parent->children[letter]);
        parent->children[letter] = NULL;
    }

}

char ** findWords(char** board, int boardSize, int* boardColSize, char ** words, int wordsSize, int* returnSize){
    *returnSize = 0;
    char **result = malloc(sizeof(char *) * wordsSize);         // worst case
    trie *root = createTrieNode();

    // add all words to trie
    for(int i = 0; i < wordsSize; i++)
        addWordToTrie(root, words[i]);

    // backtrack and search for all the words in board
    for(int r = 0; r < boardSize; r++)
        for(int c = 0; c < *boardColSize; c++)
            if(root->children[board[r][c] - 'a']) {
                backtrack(board, boardSize, *boardColSize, r, c, root, result, returnSize);
            }

    return result;
}
#endif

void
main (
  void
  )
{
  char BoarTemp[4][4] = {{'o','a','a','n'},{'e','t','a','e'},{'i','h','k','r'}, {'i','f','l','v'}};
  char **Board;
  char Boar2Temp[1][1] = {{'A'}};
  char **Board2;
  int  Index;
  int  boardColSize;
  char *word[4] = {"oath", "pea", "eat", "rain"};
  int  ReturnSize;
  char **ReturnBuffer;


  Board = calloc (4, sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    Board[Index] = calloc (4, sizeof (char));
    memcpy (Board[Index], BoarTemp[Index], 4);
  }
  boardColSize = 4;
  ReturnBuffer = findWords (Board, 4, &boardColSize, word, 4, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
//  printf ("The result is %s\n", exist (Board, 3, &boardColSize, word) ? "True" : "False");
//
//
//  Board2 = calloc (1, sizeof (char *));
//  for (Index = 0; Index < 1; Index++) {
//    Board2[Index] = calloc (1, sizeof (char));
//    memcpy (Board2[Index], Boar2Temp[Index], 4);
//  }
//  boardColSize = 1;
//
//  printf ("The result is %s\n", exist (Board2, 1, &boardColSize, word2) ? "True" : "False");

}
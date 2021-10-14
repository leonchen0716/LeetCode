#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>


#define UP       0
#define LEFT     1
#define DOWN     2
#define RIGHT    3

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

bool ExistHelper(char** board, int boardSize, int boardColSize, bool **Record, int Row, int Col, char * word) {

  int  Index;
  int  MovedRow;
  int  MovedCol;
  bool Found;


  if (*word == 0) {
    return true;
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
        board[MovedRow][MovedCol] != *word || Record[MovedRow][MovedCol] != 0) {
      continue;
    }

//    printf ("Character %c, Enter Board[%d][%d]\n", *word, MovedRow, MovedCol);
    Record[MovedRow][MovedCol] = 1;
    Found = ExistHelper (board, boardSize, boardColSize, Record, MovedRow, MovedCol, word + 1);
    Record[MovedRow][MovedCol] = 0;
    if (Found) {
      return true;
    }
  }
  return false;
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
bool exist(char** board, int boardSize, int* boardColSize, char * word, bool **Record){
//  bool **Record;
  int  Index;
  bool Found;
  int  Row;
  int  Col;


  Found = false;
  for (Row = 0; Row < boardSize; Row++) {
    for (Col = 0; Col < *boardColSize; Col++) {
      if (board[Row][Col] != *word || Record[Row][Col] != 0) {
        continue;
      }
      Record[Row][Col] = 1;
      Found = ExistHelper (board, boardSize, *boardColSize, Record, Row, Col, word + 1);
      Record[Row][Col] = 0;
      if (Found) {
        goto Done;
      }
    }
  }

Done:
//  PrintTwoDimensionalArray (Record, boardSize, *boardColSize);
//  for (Index = 0; Index < boardSize; Index++) {
//    free (Record[Index]);
//  }
//  free (Record);

  return Found;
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
char ** findWords(char** board, int boardSize, int* boardColSize, char ** words, int wordsSize, int* returnSize){
  char **ReturnWords;
  bool **Record;
  int  Index;

  *returnSize = 0;

  ReturnWords = (char **)malloc (wordsSize * sizeof (char *));
  Record = calloc (boardSize, sizeof (bool *));
  for (Index = 0; Index < boardSize; Index++) {
    Record[Index] = calloc (*boardColSize, sizeof (bool));
  }

  for (Index = 0; Index < wordsSize; Index++){
    if (exist (board, boardSize, boardColSize, words[Index], Record)) {
      ReturnWords[(*returnSize)++] = words[Index];
    }
  }
  for (Index = 0; Index < boardSize; Index++) {
    free (Record[Index]);
  }
  free (Record);
  if (*returnSize == 0) {
    return NULL;
  }
  return ReturnWords;
}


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
#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>


#define UP       0
#define LEFT     1
#define DOWN     2
#define RIGHT    3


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
bool exist(char** board, int boardSize, int* boardColSize, char * word){
  bool **Record;
  int  Index;
  bool Found;
  int  Row;
  int  Col;

  Record = calloc (boardSize, sizeof (bool *));
  for (Index = 0; Index < boardSize; Index++) {
    Record[Index] = calloc (*boardColSize, sizeof (bool));
  }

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

  for (Index = 0; Index < boardSize; Index++) {
    free (Record[Index]);
  }
  free (Record);

  return Found;
}


void
main (
  void
  )
{
  char BoarTemp[3][4] = {{'A','B','C','E'},{'S','F','C','S'},{'A','D','E','E'}};
  char **Board;
  char Boar2Temp[1][1] = {{'A'}};
  char **Board2;
  int  Index;
  int  boardColSize;
  char *word = "ABCCED";
  char *word2 = "B";

  Board = calloc (3, sizeof (char *));
  for (Index = 0; Index < 3; Index++) {
    Board[Index] = calloc (4, sizeof (char));
    memcpy (Board[Index], BoarTemp[Index], 4);
  }
  boardColSize = 4;

  printf ("The result is %s\n", exist (Board, 3, &boardColSize, word) ? "True" : "False");


  Board2 = calloc (1, sizeof (char *));
  for (Index = 0; Index < 1; Index++) {
    Board2[Index] = calloc (1, sizeof (char));
    memcpy (Board2[Index], Boar2Temp[Index], 4);
  }
  boardColSize = 1;

  printf ("The result is %s\n", exist (Board2, 1, &boardColSize, word2) ? "True" : "False");

}
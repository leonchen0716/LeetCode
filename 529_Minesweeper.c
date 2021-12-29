#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"



void BoardDfs (char **Board, int RowSize, int ColSize, int Row, int Col) {
  int CurrentRow;
  int CurrentCol;
  int Count;

  if (Row < 0 || Row >= RowSize || Col < 0 || Col >= ColSize || Board[Row][Col] != 'E') {
    return;
  }
  Count = 0;
  for (CurrentRow = Row - 1; CurrentRow <= Row + 1; CurrentRow++) {
    for (CurrentCol = Col - 1; CurrentCol <= Col + 1; CurrentCol++) {
      if (CurrentRow < 0 || CurrentRow >= RowSize || CurrentCol < 0 || CurrentCol >= ColSize) {
        continue;
      }
      if (CurrentRow == Row && CurrentCol == Col) {
        continue;
      }
      if (Board[CurrentRow][CurrentCol] == 'M') {
        Count++;
      }
    }
  }
  if (Count != 0) {
    Board[Row][Col] = Count + '0';
    return;
  }
  Board[Row][Col] = 'B';

  for (CurrentRow = Row - 1; CurrentRow <= Row + 1; CurrentRow++) {
    for (CurrentCol = Col - 1; CurrentCol <= Col + 1; CurrentCol++) {
      if (CurrentRow < 0 || CurrentRow >= RowSize || CurrentCol < 0 || CurrentCol >= ColSize) {
        continue;
      }
      if (CurrentRow == Row && CurrentCol == Col) {
        continue;
      }
      BoardDfs (Board, RowSize, ColSize, CurrentRow, CurrentCol);
    }
  }
}
//
// Let's play the minesweeper game (Wikipedia, online game)!
//
// You are given an m x n char matrix board representing the game board where:
//
// 'M' represents an unrevealed mine,
// 'E' represents an unrevealed empty square,
// 'B' represents a revealed blank square that has no adjacent mines (i.e., above, below, left, right, and all 4 diagonals),
// digit ('1' to '8') represents how many mines are adjacent to this revealed square, and
// 'X' represents a revealed mine.
// You are also given an integer array click where click = }clickr, clickc] represents the next click position among all the unrevealed squares ('M' or 'E').
//
// Return the board after revealing this position according to the following rules:
//
// If a mine 'M' is revealed, then the game is over. You should change it to 'X'.
// If an empty square 'E' with no adjacent mines is revealed, then change it to a revealed blank 'B' and all of its adjacent unrevealed squares should be revealed recursively.
// If an empty square 'E' with at least one adjacent mine is revealed, then change it to a digit ('1' to '8') representing the number of adjacent mines.
// Return the board when no more squares will be revealed.
//
// Runtime: 48 ms
// Memory Usage: 11.6 MB
//
char** updateBoard(char** board, int boardSize, int* boardColSize, int* click, int clickSize, int* returnSize, int** returnColumnSizes){
  int Row;
  int Col;
  int Index;

  //
  // Using DFS to resovle this problem.
  //
  *returnSize = boardSize;
  *returnColumnSizes = malloc (boardSize * sizeof (int));
  for (Index = 0; Index < boardSize; Index++) {
    (*returnColumnSizes)[Index] = boardColSize[Index];
  }

  Row = click[0];
  Col = click[1];

  if (board[Row][Col] == 'M') {
    board[Row][Col] = 'X';
    return board;
  }

  BoardDfs (board, boardSize, boardColSize[0], Row, Col);

  return board;
}

PrintDoulbePointer (char ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("   %c", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintTwoDimensionalArray (char ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %c", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

//
//Example 1:
//
//
//Input: board = [["E","E","E","E","E"],["E","E","M","E","E"],["E","E","E","E","E"],["E","E","E","E","E"]], click = [3,0]
//Output: [["B","1","E","1","B"],["B","1","M","1","B"],["B","1","1","1","B"],["B","B","B","B","B"]]
//Example 2:
//
//
//Input: board = [["B","1","E","1","B"],["B","1","M","1","B"],["B","1","1","1","B"],["B","B","B","B","B"]], click = [1,2]
//Output: [["B","1","E","1","B"],["B","1","X","1","B"],["B","1","1","1","B"],["B","B","B","B","B"]]
//
//
void
main (
  void
  )
{
  char Board1Temp[4][5] = {{'E','E','E','E','E'},{'E','E','M','E','E'},{'E','E','E','E','E'},{'E','E','E','E','E'}};
  char **Board1;
  char Board2Temp[4][5] = {{'B','1','E','1','B'},{'B','1','M','1','B'},{'B','1','1','1','B'},{'B','B','B','B','B'}};
  char **Board2;
  char **Board;
  int  Index;
  int  Click[2];
  int  ColSize[4] = {5, 5, 5, 5};
  int  RetSize;
  int  *RetColSize;


  Board1 = malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    Board1[Index] = malloc (5 * sizeof (char));
    memcpy (Board1[Index], Board1Temp[Index], sizeof (char) * 5);
  }
  Click[0] = 3;
  Click[1] = 0;
  PrintTwoDimensionalArray (Board1, 4, 5);
  Board = updateBoard (Board1, 4, ColSize, Click, 2, &RetSize, &RetColSize);

  PrintDoulbePointer (Board, RetSize, RetColSize);


  Board2 = malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    Board2[Index] = malloc (5 * sizeof (char));
    memcpy (Board2[Index], Board2Temp[Index], sizeof (char) * 5);
  }
  Click[0] = 1;
  Click[1] = 2;
  PrintTwoDimensionalArray (Board1, 4, 5);
  Board = updateBoard (Board1, 4, ColSize, Click, 2, &RetSize, &RetColSize);
  PrintDoulbePointer (Board, RetSize, RetColSize);

}




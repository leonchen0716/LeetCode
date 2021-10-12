#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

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

#define  DIE_TO_DIE    0
#define  LIVE_TO_DIE   1
#define  DIE_TO_LIVE   2
#define  LIVE_TO_LIVE  3


void UpdateValue (int** board, int boardSize, int boardColSize, int Row, int Col) {
  int  IndexR;
  int  IndexC;
  int  Count;

  Count = 0;
  for (IndexR = Row - 1; IndexR <= Row + 1; IndexR++) {
    for (IndexC = Col - 1; IndexC <= Col + 1; IndexC++) {
      if (IndexR == Row && IndexC == Col) {
        continue;
      }
      if (IndexR >= 0 && IndexR < boardSize && IndexC >= 0 && IndexC < boardColSize &&
         (board[IndexR][IndexC] == LIVE_TO_DIE || board[IndexR][IndexC] == LIVE_TO_LIVE)) {
        Count++;
      }
    }
  }

  if (board[Row][Col] == 0) {
    if (Count == 3) {
      board[Row][Col] = DIE_TO_LIVE;
    } else {
      board[Row][Col] = DIE_TO_DIE;
    }
  } else {
    if (Count < 2 || Count > 3 ) {
      board[Row][Col] = LIVE_TO_DIE;
    } else {
      board[Row][Col] = LIVE_TO_LIVE;
    }
  }

}

//
// According to Wikipedia's article: "The Game of Life, also known simply as Life, is a cellular automaton devised
// by the British mathematician John Horton Conway in 1970."
//
// The board is made up of an m x n grid of cells, where each cell has an initial state: live (represented by a 1)
// or dead (represented by a 0). Each cell interacts with its eight neighbors (horizontal, vertical, diagonal)
// using the following four rules (taken from the above Wikipedia article):
//
// Any live cell with fewer than two live neighbors dies as if caused by under-population.
// Any live cell with two or three live neighbors lives on to the next generation.
// Any live cell with more than three live neighbors dies, as if by over-population.
// Any dead cell with exactly three live neighbors becomes a live cell, as if by reproduction.
// The next state is created by applying the above rules simultaneously to every cell in the current state, where
// births and deaths occur simultaneously. Given the current state of the m x n grid board, return the next state.
//
// Could you solve it in-place? Remember that the board needs to be updated simultaneously: You cannot update some cells
// first and then use their updated values to update other cells.
// In this question, we represent the board using a 2D array. In principle, the board is infinite, which would cause
// problems when the active area encroaches upon the border of the array (i.e., live cells reach the border).
// How would you address these problems?
//
// Input: board = [[0,1,0],[0,0,1],[1,1,1],[0,0,0]]
// Output: [[0,0,0],[1,0,1],[0,1,1],[0,1,0]]
//
// Input: board = [[1,1],[1,0]]
// Output: [[1,1],[1,1]]
//
void gameOfLife(int** board, int boardSize, int* boardColSize){

 int   Row;
 int   Col;
 //
 // Restriction: must solve it in-place.
 //
 for (Row = 0; Row < boardSize; Row++) {
   for (Col = 0; Col < boardColSize[0]; Col++) {
     UpdateValue (board, boardSize, boardColSize[0], Row, Col);
   }
 }

 for (Row = 0; Row < boardSize; Row++) {
   for (Col = 0; Col < boardColSize[0]; Col++) {
     if (board[Row][Col] == DIE_TO_DIE || board[Row][Col] == LIVE_TO_DIE) {
       board[Row][Col] = 0;
     } else {
       board[Row][Col] = 1;
     }
   }
 }

}

int
main (
  void
  )
{

// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
// Output: true
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 20
// Output: false
//
  int Matrix1Temp[4][3] = {{0,1,0}, {0,0,1}, {1,1,1}, {0,0,0}};
  int **Matrix1;
  int Matrix2Temp[2][2] = {{1,1}, {1,0}};
  int **Matrix2;
  int Index;
  int ColSize;


  Matrix1 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  PrintTwoDimensionalArray (Matrix1, 4, 3);
  ColSize = 3;
  gameOfLife (Matrix1, 4, &ColSize);
  PrintTwoDimensionalArray (Matrix1, 4, 3);

  Matrix2 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }

  PrintTwoDimensionalArray (Matrix2, 2, 2);
  ColSize = 2;
  gameOfLife (Matrix2, 2, &ColSize);
  PrintTwoDimensionalArray (Matrix2, 2, 2);
}




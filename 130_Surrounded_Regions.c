#include <stdio.h>
#include <stdbool.h>
void
PrintMatrix (char **matrix, int TotalRow, int TotalCol) {

  int Col;
  int Row;

  printf ("\n");
  for (Row = 0; Row < TotalRow; Row++) {
    for (Col = 0; Col < TotalCol; Col++) {
       printf ("  %C", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");
}



void SolveHelper (char** board, int TotalRow, int TotalCol, int Row, int Col) {

  if (Row < 0 || Col < 0 || Row >= TotalRow || Col >= TotalCol) {
    return;
  }
  //
  // Only need hanle 'O'. 'X' indicates needdn't check and 'T' indicates already check.
  //
  if (board[Row][Col] != 'O') {
    return;
  }
  board[Row][Col] = 'T';
  SolveHelper (board, TotalRow, TotalCol, Row + 1, Col    );
  SolveHelper (board, TotalRow, TotalCol, Row,     Col + 1);
  SolveHelper (board, TotalRow, TotalCol, Row - 1, Col    );
  SolveHelper (board, TotalRow, TotalCol, Row,     Col - 1);
}
//
//Given an m x n matrix board containing 'X' and 'O', capture all regions that are 4-directionally surrounded by 'X'.
//
//A region is captured by flipping all 'O's into 'X's in that surrounded region.
//
//Input: board = [["X","X","X","X"],["X","O","O","X"],["X","X","O","X"],["X","O","X","X"]]
//Output: [["X","X","X","X"],["X","X","X","X"],["X","X","X","X"],["X","O","X","X"]]
//Explanation: Surrounded regions should not be on the border, which means that any 'O' on the border of the board are not
//flipped to 'X'. Any 'O' that is not on the border and it is not connected to an 'O' on the border will be flipped to 'X'.
//Two cells are connected if they are adjacent cells connected horizontally or vertically.
//
void solve(char** board, int boardSize, int* boardColSize){
//
// All 'O's in the boundary or connected to the boundary 'O's cannot be flipped to 'X'. they are marked 'T'.
// FInally all nodes marked 'T' are set to 'O' (Because they cannot be flipped) and others are set to 'X'.
//
  int  Row;
  int  Col;

   //
  // Mark all of the 'O' can be flipped to 'T' first.
  //
  for (Col = 0; Col < boardColSize[0]; Col++) {
    SolveHelper (board, boardSize, boardColSize[0], 0, Col);
    SolveHelper (board, boardSize, boardColSize[0], boardSize - 1, Col);
  }

  for (Row = 0; Row < boardSize; Row++) {
    SolveHelper (board, boardSize, boardColSize[0], Row, 0);
    SolveHelper (board, boardSize, boardColSize[0], Row, boardColSize[0] - 1);
  }
  //
  // Convert all 'O' to 'X' and all 'T' to 'O'. 'X" is not changed.
  //
  for (Row = 0; Row < boardSize; Row++) {
    for (Col = 0; Col < boardColSize[0]; Col++)  {
      if (board[Row][Col] == 'T') {
        board[Row][Col] = 'O';
      } else if (board[Row][Col] == 'O') {
        board[Row][Col] = 'X';
      }
    }
  }
}

void
main (
  void
  )
{
  char Matrix1Temp[4][4] = {{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}};
  char **Matrix1;
  char Matrix1Temp2[5][4] = {{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}, {'X','O','X','X'}};
  char **Matrix2;
  int  Cols[4] = {4, 4, 4, 4};
  int Index;

  Matrix1 = (char **)malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (char *)malloc (4 * sizeof (char));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (char) * 4);
  }
  PrintMatrix (Matrix1, 4, 4);

  solve (Matrix1, 4, Cols);
  PrintMatrix (Matrix1, 4, 4);

  Matrix2 = (char **)malloc (5 * sizeof (char *));
  for (Index = 0; Index < 5; Index++) {
    Matrix2[Index] = (char *)malloc (4 * sizeof (char));
    memcpy (Matrix2[Index], Matrix1Temp2[Index], sizeof (char) * 4);
  }
  PrintMatrix (Matrix2, 5, 4);

  solve (Matrix2, 5, Cols);
  PrintMatrix (Matrix2, 5, 4);
}

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


bool isValidSudoku(char** board, int boardSize, int* boardColSize){

  bool Check[9];
  int  Row;
  int  Col;
  int  Index;
  int  RowIndex;
  int  ColIndex;

  for (Row = 0; Row < 9; Row++) {
    memset (Check, 0, 9 * sizeof (bool));
    for (Col = 0; Col < 9; Col++) {
      if (board[Row][Col] == '.') {
        continue;
      }
      Index = board[Row][Col] - '1';
      if (Check[Index]) {
        return false;
      }
      Check[Index] = true;
    }
  }
  for (Col = 0; Col < 9; Col++) {
    memset (Check, 0, 9 * sizeof (bool));
    for (Row = 0; Row < 9; Row++) {
      if (board[Row][Col] == '.') {
        continue;
      }
      Index = board[Row][Col] - '1';
      if (Check[Index]) {
        return false;
      }
      Check[Index] = true;
    }
  }

  for (RowIndex = 0; RowIndex < 9; RowIndex += 3) {
    for (ColIndex = 0; ColIndex < 9; ColIndex += 3) {
      memset (Check, 0, 9 * sizeof (bool));
      for (Row = 0; Row < 3; Row++) {
        for (Col = 0; Col < 3; Col++) {
          if (board[Row + RowIndex][Col + ColIndex] == '.') {
            continue;
          }
          Index = board[Row + RowIndex][Col + ColIndex] - '1';
          if (Check[Index]) {
            return false;
          }
          Check[Index] = true;
        }
      }
    }
  }
  return true;


}
void
main (
  void
  )
{
  char Board1[9][9] = {{'5','3','.','.','7','.','.','.','.'}
                      ,{'6','.','.','1','9','5','.','.','.'}
                      ,{'.','9','8','.','.','.','.','6','.'}
                      ,{'8','.','.','.','6','.','.','.','3'}
                      ,{'4','.','.','8','.','3','.','.','1'}
                      ,{'7','.','.','.','2','.','.','.','6'}
                      ,{'.','6','.','.','.','.','2','8','.'}
                      ,{'.','.','.','4','1','9','.','.','5'}
                      ,{'.','.','.','.','8','.','.','7','9'}};
  int BoardColSize  = 9;

  //
  // TODO, the test case cannot wok. need think how create test correctly.
  //
  printf ("The board is valid %s\n", isValidSudoku (Board1, 9, &BoardColSize) ? "True" : "False");
}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#if 0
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
#endif
//
//Runtime  0     ms  Beats  100.00%
//Memory   9.23  MB  Beats  65.57%
//
bool isValidSudoku(char** board, int boardSize, int* boardColSize){
   int  Row;
   int  Col;
   int  StartRow;
   int  EndRow;
   int  StartCol;
   int  EndCol;

   for (Row = 0; Row < 9; Row++) {
     for (Col = 0; Col < 9; Col++) {
       if (board[Row][Col] == '.') {
         continue;
       }
       for (int i = 0; i < 9; i++) {
         if (i != Row && board[Row][Col] == board[i][Col]) {
           return false;
         }
         if (i != Col && board[Row][Col] == board[Row][i]) {
           return false;
         }
       }
       StartRow = Row / 3 * 3;
       EndRow   = Row / 3 * 3 + 3;
       StartCol = Col / 3 * 3;
       EndCol   = Col / 3 * 3 + 3;
       for (int i = StartRow; i < EndRow; i++) {
         for (int j = StartCol; j < EndCol; j++) {
           if (i != Row && j != Col && board[Row][Col] == board[i][j]) {
             return false;
           }
         }
       }
     }
   }
   return true;
}

void
PrintBoard (
  char **Board
  )
{
  int   Row;
  int   Col;

  printf ("\n");

  for (Row = 0; Row < 9; Row++) {
    for (Col = 0; Col < 9; Col++) {
      printf ("  %c", Board[Row][Col]);
    }
    printf ("\n");
  }

}

void
main (
  void
  )
{
                          //0   1   2   3   4   5   6   7   8
  char BoardTemp[9][9] = {{'5','3','.','.','7','.','.','.','.'}
                      ,{'6','.','.','1','9','5','.','.','.'}
                      ,{'.','9','8','.','.','.','.','6','.'}
                      ,{'8','.','.','.','6','.','.','.','3'}
                      ,{'4','.','.','8','.','3','.','.','1'}
                      ,{'7','.','.','.','2','.','.','.','6'}
                      ,{'.','6','.','.','.','.','2','8','.'}
                      ,{'.','.','.','4','1','9','.','.','5'}
                      ,{'.','.','.','.','8','.','.','7','9'}};
  int BoardColSize  = 9;
  char **Board1;
  int Index;

  //
  // Cannot use BoardTemp[9][9] to call function directly.
  // Therefore, allocate memory and copy the temp to the allocated
  // memory. And then use the memory to call function.
  //
  Board1 = (char **) malloc (9 * sizeof (char *));
  for (Index = 0; Index < 9; Index++) {
    Board1[Index] = (char *) malloc (9 * sizeof (char));
    memcpy (Board1[Index], BoardTemp[Index], 9);
  }
                           //0   1   2   3   4   5   6   7   8
//  char Board1[9][9] = 0 {{'5','3','.','.','7','.','.','.','.'}
//                      1 ,{'6','.','.','1','9','5','.','.','.'}
//                      2 ,{'.','9','8','.','.','.','.','6','.'}
//                      3 ,{'8','.','.','.','6','.','.','.','3'}
//                      4 ,{'4','.','.','8','.','3','.','.','1'}
//                      5 ,{'7','.','.','.','2','.','.','.','6'}
//                      6 ,{'.','6','.','.','.','.','2','8','.'}
//                      7 ,{'.','.','.','4','1','9','.','.','5'}
//                      8 ,{'.','.','.','.','8','.','.','7','9'}};
  printf ("print board1....\n");
  PrintBoard (Board1);

  //
  // TODO, the test case cannot wok. need think how create test correctly.
  //
  printf ("The board is valid %s\n", isValidSudoku (Board1, 9, &BoardColSize) ? "True" : "False");
}
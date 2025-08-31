#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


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

#if 0
bool DpRow[9][9] = {false};
bool DpCol[9][9] = {false};
bool DpBox[9][9] = {false};

void SetDpTable (char** board){
  int Row;
  int Col;
  int Num;
  //
  // Because the DpRow, DpCol and DpBox is module variable, need init every time.
  //
  for (Row = 0; Row < 9; Row++) {
    memset (DpRow[Row], 0, 9);
    memset (DpCol[Row], 0, 9);
    memset (DpBox[Row], 0, 9);
  }

  for (Row = 0; Row < 9; Row++) {
    for (Col = 0; Col < 9; Col++) {
      if (board[Row][Col] == '.') {
        continue;
      }
      Num = board[Row][Col] - '1';
      DpRow[Row][Num] = true;
      DpCol[Col][Num] = true;
      DpBox[Row / 3 * 3 + Col / 3][Num] = true;
    }
  }
}

bool FindUnassignedItem (char** board, int *Row, int *Col) {

  for (*Row = 0; *Row < 9; (*Row)++) {
    for (*Col = 0; *Col < 9; (*Col)++) {
      if (board[*Row][*Col] == '.') {
        return true;
      }
    }
  }
  return false;
}

bool IsSafeItem (int Row, int Col, char Num) {

  if (!DpRow[Row][Num] && !DpCol[Col][Num] && !DpBox[Row / 3 * 3 + Col / 3][Num]) {
    return true;
  }
  return false;
}

void SetBoradItem (char** board, int Row, int Col, char Num) {
  DpRow[Row][Num]                   = true;
  DpCol[Col][Num]                   = true;
  DpBox[Row / 3 * 3 + Col / 3][Num] = true;
  board[Row][Col]                   = Num + '1';
}

void ClearBoradItem (char** board, int Row, int Col, int Num) {
  DpRow[Row][Num]                   = false;
  DpCol[Col][Num]                   = false;
  DpBox[Row / 3 * 3 + Col / 3][Num] = false;
  board[Row][Col]                   = '.';
}

bool SolveBoard (char** board) {

  int  Row;
  int  Col;
  char Num;

  if (!FindUnassignedItem (board, &Row, &Col)) {
    return true;
  }

  for (Num = 0; Num < 9; Num++) {
    if (IsSafeItem (Row, Col, Num)) {
      SetBoradItem (board, Row, Col, Num);
      if (SolveBoard (board)) {
        return true;
      }
      ClearBoradItem (board, Row, Col, Num);
    }
  }
  return false;
}

//
// This solution uses backtracking and dynamic programing method.
// The submit solution is 8ms
//
void solveSudoku (char** board, int boardSize, int* boardColSize) {

  SetDpTable (board);
  SolveBoard (board);
}

#endif
#if 0
bool DpRow[9][9] = {false};
bool DpCol[9][9] = {false};
bool DpBox[9][9] = {false};

void SetDpTable (char** board){
  int Row;
  int Col;
  int Num;

  for (Row = 0; Row < 9; Row++) {
    memset (DpRow[Row], 0, 9);
    memset (DpCol[Row], 0, 9);
    memset (DpBox[Row], 0, 9);
  }

  for (Row = 0; Row < 9; Row++) {
    for (Col = 0; Col < 9; Col++) {
      if (board[Row][Col] == '.') {
        continue;
      }
      Num = board[Row][Col] - '1';
      DpRow[Row][Num] = true;
      DpCol[Col][Num] = true;
      DpBox[Row / 3 * 3 + Col / 3][Num] = true;
    }
  }
}

bool FindUnassignedItem (char** board, int r, int c, int *Row, int *Col) {

  *Row = r;
  for (*Col = c; *Col < 9; (*Col)++) {
    if (board[*Row][*Col] == '.') {
      return true;
    }
  }

  for (*Row = r + 1; *Row < 9; (*Row)++) {
    for (*Col = 0; *Col < 9; (*Col)++) {
      if (board[*Row][*Col] == '.') {
        return true;
      }
    }
  }
  return false;
}

bool IsSafeItem (int Row, int Col, char Num) {

  if (!DpRow[Row][Num] && !DpCol[Col][Num] && !DpBox[Row / 3 * 3 + Col / 3][Num]) {
    return true;
  }
  return false;
}

void SetBoradItem (char** board, int Row, int Col, char Num) {
  DpRow[Row][Num]                   = true;
  DpCol[Col][Num]                   = true;
  DpBox[Row / 3 * 3 + Col / 3][Num] = true;
  board[Row][Col]                   = Num + '1';
}

void ClearBoradItem (char** board, int Row, int Col, int Num) {
  DpRow[Row][Num]                   = false;
  DpCol[Col][Num]                   = false;
  DpBox[Row / 3 * 3 + Col / 3][Num] = false;
  board[Row][Col]                   = '.';
}

bool SolveBoard (char** board, int r, int c) {

  int  Row;
  int  Col;
  char Num;

  if (!FindUnassignedItem (board, r, c, &Row, &Col)) {
    return true;
  }

  for (Num = 0; Num < 9; Num++) {
    if (IsSafeItem (Row, Col, Num)) {
      SetBoradItem (board, Row, Col, Num);
      if (SolveBoard (board, Row, Col)) {
        return true;
      }
      ClearBoradItem (board, Row, Col, Num);
    }
  }
  return false;
}

//
// This solution uses backtracking and dynamic programing method.
// The submit solution is 8ms
//
//
// Runtime  118  ms   Beats   67.65%
// Memory   9.56 MB   Beats   5.39%
//
void solveSudoku (char** board, int boardSize, int* boardColSize) {

  SetDpTable (board);
  SolveBoard (board, 0, 0);
}
#endif
#if 0
int DpRow[9];
int DpCol[9];
int DpBox[9];

void SetDpTable (char** board){
  int Row;
  int Col;
  int Num;

  for (int i = 0; i < 9; i++) {
    DpRow[i] = 0;
    DpCol[i] = 0;
    DpBox[i] = 0;
  }


  for (Row = 0; Row < 9; Row++) {
    for (Col = 0; Col < 9; Col++) {
      if (board[Row][Col] == '.') {
        continue;
      }

      DpRow[Row] |= 1 << (board[Row][Col] - '1');
      DpCol[Col] |= 1 << (board[Row][Col] - '1');
      DpBox[Row / 3 * 3 + Col / 3] |= 1 << (board[Row][Col] - '1');
    }
  }
}

bool FindUnassignedItem (char** board, int r, int c, int *Row, int *Col) {

  *Row = r;
  for (*Col = c; *Col < 9; (*Col)++) {
    if (board[*Row][*Col] == '.') {
      return true;
    }
  }

  for (*Row = r + 1; *Row < 9; (*Row)++) {
    for (*Col = 0; *Col < 9; (*Col)++) {
      if (board[*Row][*Col] == '.') {
        return true;
      }
    }
  }
  return false;
}

bool IsSafeItem (int Row, int Col, char Num) {

  if (((DpRow[Row] | DpCol[Col] | DpBox[Row / 3 * 3 + Col / 3]) & (1 << Num)) == 0) {
    return true;
  }
  return false;
}

void SetBoradItem (char** board, int Row, int Col, char Num) {
  DpRow[Row] |= 1 << Num;
  DpCol[Col] |= 1 << Num;
  DpBox[Row / 3 * 3 + Col / 3] |= 1 << Num;
  board[Row][Col]                   = Num + '1';
}

void ClearBoradItem (char** board, int Row, int Col, int Num) {
  DpRow[Row]                   &= ~(1 << Num);
  DpCol[Col]                   &= ~(1 << Num);
  DpBox[Row / 3 * 3 + Col / 3] &= ~(1 << Num);
  board[Row][Col]               = '.';
}

bool SolveBoard (char** board, int r, int c) {

  int  Row;
  int  Col;
  char Num;

  if (!FindUnassignedItem (board, r, c, &Row, &Col)) {
    return true;
  }

  for (Num = 0; Num < 9; Num++) {
    if (IsSafeItem (Row, Col, Num)) {
      SetBoradItem (board, Row, Col, Num);
      if (SolveBoard (board, Row, Col)) {
        return true;
      }
      ClearBoradItem (board, Row, Col, Num);
    }
  }
  return false;
}

//
// This solution uses backtracking and dynamic programing method.
// The submit solution is 8ms
//
// Runtime   195  ms   Beats   62.74%
// Memory    9.43 MB   Beats   5.39%
//
void solveSudoku (char** board, int boardSize, int* boardColSize) {

  SetDpTable (board);
  SolveBoard (board, 0, 0);
}
#endif

typedef struct {
  int   Row;
  int   Col;
}ITEM;

int DpRow[9];
int DpCol[9];
int DpBox[9];

int GetNum (char** board, int Row, int Col) {
  int   Num;
  int   Res;

  Res  = 0;
  Num = DpRow[Row] | DpCol[Col] | DpBox[Row / 3 * 3 + Col / 3];
  for (int i = 0; i < 9; i ++) {
    if ((Num & (1 << i )) == 0) {
      if (Res != 0) {
        return 0;
      }
      Res = i + 1;
    }
  }
//  if (Res != 0) {
//    printf ("Row=%d, Col=%d, Res=%d\n", Row, Col, Res);
//  }
  return Res;
}

void SetBoradItem (char** board, int Row, int Col, char Num) {
  DpRow[Row] |= 1 << Num;
  DpCol[Col] |= 1 << Num;
  DpBox[Row / 3 * 3 + Col / 3] |= 1 << Num;
  board[Row][Col]                   = Num + '1';
}

void ClearBoradItem (char** board, int Row, int Col, int Num) {
  DpRow[Row]                   &= ~(1 << Num);
  DpCol[Col]                   &= ~(1 << Num);
  DpBox[Row / 3 * 3 + Col / 3] &= ~(1 << Num);
  board[Row][Col]               = '.';
}

bool FindUnassignedItem (char** board, int r, int c, int *Row, int *Col) {

  *Row = r;
  for (*Col = c; *Col < 9; (*Col)++) {
    if (board[*Row][*Col] == '.') {
      return true;
    }
  }

  for (*Row = r + 1; *Row < 9; (*Row)++) {
    for (*Col = 0; *Col < 9; (*Col)++) {
      if (board[*Row][*Col] == '.') {
        return true;
      }
    }
  }
  return false;
}

bool IsSafeItem (int Row, int Col, char Num) {

  if (((DpRow[Row] | DpCol[Col] | DpBox[Row / 3 * 3 + Col / 3]) & (1 << Num)) == 0) {
    return true;
  }
  return false;
}

bool SolveBoard (char** board, int r, int c) {

  int  Row;
  int  Col;
  char Num;

  if (!FindUnassignedItem (board, r, c, &Row, &Col)) {
    return true;
  }

  for (Num = 0; Num < 9; Num++) {
    if (IsSafeItem (Row, Col, Num)) {
      SetBoradItem (board, Row, Col, Num);
      if (SolveBoard (board, Row, Col)) {
        return true;
      }
      ClearBoradItem (board, Row, Col, Num);
    }
  }
  return false;
}

//
// This solution uses backtracking and dynamic programing method.
// The submit solution is 8ms
//
// Runtime   178  ms   Beats   62.99%
// Memory    9.66 MB   Beats   5.39%
//
void solveSudoku (char** board, int boardSize, int* boardColSize) {
  ITEM   Items[81];
  int    Cnt;
  int    Cur;
  int    NewCnt;
  int    Num;
  int    Row;
  int    Col;

  //
  // using Queue to get correct answer first.
  // If cannot find any one, using back tracking to use try and error method.
  //
  for (int i = 0; i < 9; i++) {
    DpRow[i] = 0;
    DpCol[i] = 0;
    DpBox[i] = 0;
  }

  Cnt = 0;
  for (Row = 0; Row < 9; Row++) {
    for (Col = 0; Col < 9; Col++) {
      if (board[Row][Col] == '.') {
        Items[Cnt].Row = Row;
        Items[Cnt].Col = Col;
        Cnt++;
        continue;
      }
      DpRow[Row] |= 1 << (board[Row][Col] - '1');
      DpCol[Col] |= 1 << (board[Row][Col] - '1');
      DpBox[Row / 3 * 3 + Col / 3] |= 1 << (board[Row][Col] - '1');
    }
  }
  while (Cnt > 0) {
    NewCnt = 0;
    for (int i = 0; i < Cnt; i ++) {
      Num = GetNum (board, Items[i].Row, Items[i].Col);
      if (Num != 0) {
        SetBoradItem (board, Items[i].Row, Items[i].Col, Num - 1);
      } else {
        Items[NewCnt] = Items[i];
        NewCnt++;
      }
    }
//    printf ("Cnt = %d , NewCnt = %d\n", Cnt, NewCnt);
    if (Cnt == NewCnt) {
      break;
    }
    Cnt = NewCnt;
  }
  SolveBoard (board, 0, 0);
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
                          //0   1   2   3   4   5   6   7   8
  char BoardTemp2[9][9] = {{'.','.','9','7','4','8','.','.','.'},
                           {'7','.','.','.','.','.','.','.','.'},
                           {'.','2','.','1','.','9','.','.','.'},
                           {'.','.','7','.','.','.','2','4','.'},
                           {'.','6','4','.','1','.','5','9','.'},
                           {'.','9','8','.','.','.','3','.','.'},
                           {'.','.','.','8','.','3','.','2','.'},
                           {'.','.','.','.','.','.','.','.','6'},
                           {'.','.','.','2','7','5','9','.','.'}};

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

  solveSudoku (Board1, 9, &BoardColSize);

  printf ("print board1....\n");
  PrintBoard (Board1);

//                          //0   1   2   3   4   5   6   7   8
//  char BoardTemp2[9][9] = {{'.','.','9','7','4','8','.','.','.'},
//                           {'7','.','.','.','.','.','.','.','.'},
//                           {'.','2','.','1','.','9','.','.','.'},
//                           {'.','.','7','.','.','.','2','4','.'},
//                           {'.','6','4','.','1','.','5','9','.'},
//                           {'.','9','8','.','.','.','3','.','.'},
//                           {'.','.','.','8','.','3','.','2','.'},
//                           {'.','.','.','.','.','.','.','.','6'},
//                           {'.','.','.','2','7','5','9','.','.'}};
  for (Index = 0; Index < 9; Index++) {
    memcpy (Board1[Index], BoardTemp2[Index], 9);
  }
  printf ("print board1....\n");
  PrintBoard (Board1);

  solveSudoku (Board1, 9, &BoardColSize);

  printf ("print board1....\n");
  PrintBoard (Board1);

}
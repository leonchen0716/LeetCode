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

//
// The commented part is copied from leetcode and the spend time is 0ms. The algorithm is very similar my solution.
// I don't know why the solutoin is faster than my solution. Looks like our solution is verfy similar.
// There are two major different parts for these two solutions:
// 1. I use moudle array to store the record but this solution uses local variable.
// 2. My solution is more modulalize. It indicates I neee call more functions in the code.
//
//bool solve(char **board, int boardRowSize, int boardColSize,bool row_array[][9],bool col_array[][9],bool Sudoku_sub_array[][9],int start_i,int start_j) {
//
//	int i = start_i;
//	int j = start_j+1;
//	for (; i < 9; i++,j=0)//当进行下一行的时候，j需要赋0，表示从下一行的第一列开始遍历了
//	{
//		for (; j < 9; j++)
//		{
//			if (board[i][j]!='.')//已经填写的就跳过
//			{
//				continue;
//			}else{
//				int k=0;
//				for (; k < 9; k++)//k表示填写的数字，1~9。
//				{
//					if (!row_array[i][k] && !col_array[j][k]  && !Sudoku_sub_array[i/3*3+j/3][k] )//只有行，列，3x3小格都允许的时候才填写该数字，并且把相应的位置设置为true
//					{
//						board[i][j]=k+'1';
//						row_array[i][k]=true;
//						col_array[j][k]=true;
//						Sudoku_sub_array[i/3*3+j/3][k]=true;
//						bool result_flag = solve(board,9,9,row_array,col_array,Sudoku_sub_array,i,j);//然后尝试后面一个未填写的元素
//						if (!result_flag)//如果填写失败，则进行还原操作，以及返回false。
//						{
//							board[i][j]='.';
//							row_array[i][k]=false;
//							col_array[j][k]=false;
//							Sudoku_sub_array[i/3*3+j/3][k]=false;
//							continue;
//						}else//如果填写成功，则返回true
//						{
//							return true;
//						}
//					}
//				}
//				if (k==9)//当数字1~9都试过，则说明没有合适的，返回false
//				{
//					return false;
//				}
//			}
//		}
//
//	}
//	bool flag=true;
//	for (int i = 0; i < 9; i++)//当（0，0）到（9，9）都遍历了，那么需要确认是否所有的位置都已经被占用
//	{
//		for (int j = 0; j < 9; j++)
//		{
//			if (!(row_array[i][j] && col_array[i][j] && Sudoku_sub_array[i][j]))//只要有一个元素未被占用，那么就返回false
//			{
//				return false;
//			}
//		}
//	}
////	if (flag)//如果都占用了，那么说明已经解决了，返回true
////	{
//		return true;
////	}
////	return false;
//}
//
//void solveSudoku(char **board, int boardRowSize, int *boardColSize) {
//	bool row_array[9][9]={false};
//	bool col_array[9][9]={false};
//	bool Sudoku_sub_array[9][9]={false};
//	for (int i = 0; i < 9; i++)//先记录目前不需要填写的数字，true表示已经被占用了
//	{
//		for (int j = 0; j < 9; j++)
//		{
//			if (board[i][j]=='.')
//			{
//				continue;
//			}else{
//				int number = board[i][j]-'1';
//				if (number>=0 && number<9)
//				{
//					row_array[i][number]=true;//按行记录
//					col_array[j][number] = true;//按列记录
//					Sudoku_sub_array[i/3*3+j/3][number] = true;//3x3小九宫格记录
//				}else
//				{
//					return;
//				}
//			}
//		}
//	}
//	solve(board,9,9,row_array,col_array,Sudoku_sub_array,0,-1);
//}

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
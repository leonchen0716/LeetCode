#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

//#if 1
void
PrintArray (double *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", (int)matrix[Row]);
  }
  printf ("\n");
}



const double mTolerant = 0.00001;

bool mRes;

int AddItem (double *Array, int Size, int Insert, double Value) {
  int Index;

  for (Index = Size - 1; Index >= Insert; Index--) {
    Array[Index + 1] = Array[Index];
  }
  Array[Index + 1] = Value;
  return Size + 1;
}

int RemoveItem (double *Array, int Size, int Remove) {
  int Index;

  for (Index = Remove + 1; Index < Size; Index++) {
    Array[Index - 1] = Array[Index];
  }
  return Size - 1;
}

void Dfs (double *Dcards, int Size) {
  double Cal[4];
  int       Select1;
  int       Select2;
  int       Index;
  double    S1Value;
  double    S2Value;
  double    Res;

  if (mRes) {
    return;
  }
  if (Size == 1) {
    Res = 24 > Dcards[0] ? 24 - Dcards[0] : Dcards[0] - 24;
    if (Res < mTolerant) {
      mRes = true;
    }
    return;
  }

  for (Select1 = 0; Select1 < Size - 1; Select1++) {
    for (Select2 = Select1 + 1; Select2 < Size; Select2++) {
      S1Value = Dcards[Select1];
      S2Value = Dcards[Select2];

      Cal[0] = S1Value + S2Value;
      Cal[1] = S1Value - S2Value;
      Cal[2] = S2Value - S1Value;
      Cal[3] = S1Value * S2Value;

      RemoveItem (Dcards, Size, Select2);
      RemoveItem (Dcards, Size - 1, Select1);
      for (Index = 0; Index < 4; Index++) {
        Dcards[Size - 2] = Cal[Index];
        Dfs (Dcards, Size - 1);
      }
      if ((S2Value > 0 ? S2Value : -S2Value) > mTolerant) {
        Dcards[Size - 2] = S1Value / S2Value;
        Dfs (Dcards, Size - 1);
      }

      if ((S1Value > 0 ? S1Value : -S1Value) > mTolerant) {
        Dcards[Size - 2] = S2Value / S1Value;
        Dfs (Dcards, Size - 1);
      }
      AddItem (Dcards, Size - 2, Select1, S1Value);
      AddItem (Dcards, Size - 1, Select2, S2Value);
    }
  }
}

//
// You are given an integer array cards of length 4. You have four cards, each containing a number
// in the range [1, 9]. You should arrange the numbers on these cards in a mathematical expression
// using the operators ['+', '-', '*', '/'] and the parentheses '(' and ')' to get the value 24.
//
// You are restricted with the following rules:
//
// The division operator '/' represents real division, not integer division.
// For example, 4 / (1 - 2 / 3) = 4 / (1 / 3) = 12.
// Every operation done is between two numbers. In particular, we cannot use '-' as a unary operator.
// For example, if cards = [1, 1, 1, 1], the expression "-1 - 1 - 1 - 1" is not allowed.
// You cannot concatenate numbers together
// For example, if cards = [1, 2, 1, 2], the expression "12 + 12" is not valid.
// Return true if you can get such expression that evaluates to 24, and false otherwise.
//
//  Runtime: 4 ms
//  Memory Usage: 5.4 MB
//
bool judgePoint24(int* cards, int cardsSize){
  double DCards[4];
  int    Index;
  int    Size;

  //
  // My idea is correct. unfortunately, init double array code is wrong....
  //
  for (Index = 0; Index < cardsSize; Index++) {
    DCards[Index] = cards[Index];
  }

  Size = 4;
  mRes = false;
  Dfs (DCards, Size);
  return mRes;
}

void TestRemoveAddFun (double *Dcards, int Size) {

  int    Select1;
  int    Select2;
  double    S1Value;
  double    S2Value;

  for (Select1 = 0; Select1 < Size; Select1++) {
    for (Select2 = Select1 + 1; Select2 < Size; Select2++) {
      S1Value = Dcards[Select1];
      S2Value = Dcards[Select2];

      RemoveItem (Dcards, Size, Select2);
      PrintArray (Dcards, Size - 1);
      RemoveItem (Dcards, Size - 1, Select1);
      PrintArray (Dcards, Size - 2);

      AddItem (Dcards, Size - 2, Select1, S1Value);
      PrintArray (Dcards, Size - 1);
      AddItem (Dcards, Size - 1, Select2, S2Value);
      PrintArray (Dcards, Size);

    }
  }
}
//#endif

//
// Solution from LeetCode
//
//#if 0
//float calculate(float num1, float num2, char oper)
//{
//    switch(oper) {
//        case '+':
//            return (float)num1 + (float)num2;
//            break;
//        case '-':
//            return (float)num1 - (float)num2;
//            break;
//        case '*':
//            return (float)num1 * (float)num2;
//            break;
//        case '/':
//            if (num2 == 0)
//                return -1000;
//            return (float)num1 / (float)num2;
//            break;
//        default:
//            printf("wrong!");
//            return 0;
//    }
//}
//
//bool judgePoint24(int* nums, int numsSize)
//{
//    int i, j, k, l;
//    int x, y, z;
//    int t;
//    int opersSize = 4;
//    int sum = 6;
//    float cal[3];
//    int sign[3];
//    float ans;
//    char oper[4] = {'+', '-', '*', '/'};
//
//    // choose numbers location
//    for (i = 0; i < numsSize; i ++) {
//
//        for (j = 0; j < numsSize; j ++) {
//            if (j == i) continue;
//
//            for (k = 0; k < numsSize; k ++) {
//                if (k == i || k == j) continue;
//                l = sum - (i + j + k);      // done
//
//                // choose operators location
//                for (x = 0; x < opersSize; x ++) {
//                    sign[0] = 0;
//                    if (x <= 1) sign[0] = 1;
//                    for (y = 0; y < opersSize; y ++) {
//                        sign[1] = 0;
//                        if (y <= 1) sign[1] = 1;
//
//                        for (z = 0; z < opersSize; z ++) {      //done
//                            sign[2] = 0;
//                            if (z <= 1) sign[2] = 1;
//                            /*
//                            if (x == 3 && y == 1 && z == 3) {
//                                printf("%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                printf("sign:%d, %d, %d\n", sign[0], sign[1], sign[2]);
//                            }*/
//                            // choose operate order
//                            // have different operator like '+' and '*'
//                            if ((sign[0] ^ sign[1]) || (sign[0] ^ sign[2]) || (sign[1] ^ sign[2])) {
//                                // ((i+j)*k)/l:012
//                                cal[0] = calculate(nums[i], nums[j], oper[x]);
//                                cal[1] = calculate(cal[0], nums[k], oper[y]);
//                                cal[2] = calculate(cal[1], nums[l], oper[z]);
//                                ans = cal[2]>24?cal[2]-24:24-cal[2];
//                                if (ans < 0.0001) {
//                                    printf("012:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                                // (i+j)*(k-l):021
//                                cal[0] = calculate(nums[i], nums[j], oper[x]);
//                                cal[2] = calculate(nums[k], nums[l], oper[z]);
//                                cal[1] = calculate(cal[0], cal[2], oper[y]);
//                                ans = cal[1]>24?cal[1]-24:24-cal[1];
//                                if (ans < 0.0001) {
//                                    printf("021:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                                // (i*(j+k))/l:102
//                                cal[1] = calculate(nums[j], nums[k], oper[y]);
//                                cal[0] = calculate(nums[i], cal[1], oper[x]);
//                                cal[2] = calculate(cal[0], nums[l], oper[z]);
//                                ans = cal[2]>24?cal[2]-24:24-cal[2];
//                                if (ans < 0.0001) {
//                                    printf("102:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                                // i/((j+k)*l):120
//                                cal[1] = calculate(nums[j], nums[k], oper[y]);
//                                cal[2] = calculate(cal[1], nums[l], oper[z]);
//                                cal[0] = calculate(nums[i], cal[2], oper[x]);
//                                ans = cal[0]>24?cal[0]-24:24-cal[0];
//                                if (ans < 0.0001) {
//                                    printf("120:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                                // i/(j*¡]k+l)):210
//                                cal[2] = calculate(nums[k], nums[l], oper[z]);
//                                cal[1] = calculate(nums[j], cal[2], oper[y]);
//                                cal[0] = calculate(nums[i], cal[1], oper[x]);
//                                ans = cal[0]>24?cal[0]-24:24-cal[0];
//                                if (ans < 0.0001) {
//                                    printf("%f, %f, %f\n", cal[2], cal[1], cal[0]);
//                                    printf("%d\n",abs(cal[0] - 24));
//                                    printf("210:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                            }
//                            else {
//                                cal[0] = calculate(nums[i], nums[j], oper[x]);
//                                cal[1] = calculate(cal[0], nums[k], oper[y]);
//                                cal[2] = calculate(cal[1], nums[l], oper[z]);
//                                ans = cal[2]>24?cal[2]-24:24-cal[2];
//                                if (ans < 0.0001) {
//                                    printf("ori:%d %c %d %c %d %c %d\n",nums[i], oper[x], nums[j], oper[y], nums[k], oper[z], nums[l]);
//                                    return true;
//                                }
//                            }
//
//                        }
//
//                    }
//
//
//                }
//
//            }
//
//        }
//
//    }
//    return false;
//}
//#endif
//
// Example 1:
//
// Input: cards = [4,1,8,7]
// Output: true
// Explanation: (8-4) * (7-1) = 24
// Example 2:
//
// Input: cards = [1,2,1,2]
// Output: false
//
void
main (
  void
  )
{
  int Nums1[] = {4,1,8,7};
  int Nums2[] = {1,2,1,2};
  int Nums3[] = {1,3 ,4, 6};
  int Nums4[] = {1,8,7,3};
  int Nums5[] = {1,4, 6, 1};
  int Nums6[] = {1,5, 9, 1};
  double Nums11[] = {4,1,8,7};

//  TestRemoveAddFun (Nums11, 4);

  printf ("judgePoint24 is %s\n", judgePoint24 (Nums1, 4) ? "True" : "False");
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums2, 4) ? "True" : "False");
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums1, 4) ? "True" : "False");
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums3, 4) ? "True" : "False");  // expected true. But why result is false.
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums4, 4) ? "True" : "False");  // expected true. But why result is false.
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums5, 4) ? "True" : "False");  // expected true. But why result is false.
  printf ("judgePoint24 is %s\n", judgePoint24 (Nums6, 4) ? "True" : "False");  // expected true. But why result is false.

}



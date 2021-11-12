#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

int MyPow (int a, int n) {
  if (n == 0) {
    return 1;
  }
  if (n == 1) {
    return a % 1337;
  }
  //
  // a^n %k = (a^(n/2) %k) * (a^(n - n/2) % k) %k
  //
  return MyPow (a % 1337, n / 2) *  MyPow (a % 1337, n - n / 2) % 1337;
}

//
// Your task is to calculate ab mod 1337 where a is a positive integer and b is an extremely
// large positive integer given in the form of an array.
//
int superPow(int a, int* b, int bSize){
  //
  // (x * y) % K = (x % k) * (y % k) % k
  // a^ (x +y) = a^x * a^y
  // a^ (x * y) = (a^x)^y
  // a^(10*x+y)%k = ((((a^x)%k)^10)%k * (a^y)%k) %k
  //
  // let f(a, b) is a^b %k
  // it will be f(f(a,x), 10) * f(a,y) % k
  //
  int Res;
  int Index;

  Res = 1;
  for (int Index = 0; Index < bSize; Index++) {
    Res = MyPow(Res, 10) * MyPow(a, b[Index]) % 1337;
  }
  return Res;

}
//
// Example 1:
//
// Input: a = 2, b = [3]
// Output: 8
// Example 2:
//
// Input: a = 2, b = [1,0]
// Output: 1024
// Example 3:
//
// Input: a = 1, b = [4,3,3,8,5,2]
// Output: 1
// Example 4:
//
// Input: a = 2147483647, b = [2,0,0]
// Output: 1198
//
void
main (
  void
  )
{
  int Num1[1] = {3};
  int Num2[2] = {1, 0};
  int Num3[6] = {4,3,3,8,5,2};
  int Num4[3] = {2,0,0};

  printf ("The Value is %d\n", superPow (2, Num1, 1));
  printf ("The Value is %d\n", superPow (2, Num2, 2));
  printf ("The Value is %d\n", superPow (1, Num3, 6));
  printf ("The Value is %d\n", superPow (2147483647, Num4, 3));
}




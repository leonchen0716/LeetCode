#include <stdio.h>
#include <stdlib.h>
typedef char bool;
#define false 0
#define true 1


double myPow(double x, int n) {
  double y = 1.0;
  bool t=n>0;
  if(n==0)return 1.0;
  if(n<0)n=-n;
  for(;;n>>=1){
    if(n&1){
      y*=x;
    }
    if(n<2)break;
    x*=x;
  }
  return t?y:1/y;
}


double myPow(double x, int n){  
   if(n == 0)
     return 1;
   double t = myPow(x, n/2);
   if(n % 2 == 0)
        return t*t;
   else{
      if(n > 0)
         return x*t*t;
      else 
        return (t*t) / x;
  }
}

main (
  void
  )
{


}
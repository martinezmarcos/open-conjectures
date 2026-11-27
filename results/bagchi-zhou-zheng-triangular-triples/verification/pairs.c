// All pairs 1<=a<b<=N with T_a*T_b+1 a perfect square (T_k=k(k+1)/2).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef unsigned long long u64;
static int issq(u128 x){
  long double r=sqrtl((long double)x); u128 s=(u128)r;
  while(s*s>x) s--; while((s+1)*(s+1)<=x) s++; return s*s==x; }
int main(int argc,char**argv){
  long N=atol(argv[1]);
  #pragma omp parallel for schedule(dynamic,16)
  for(long a=1;a<=N;a++){
    u128 Ta=(u128)a*(a+1)/2;
    for(long b=a+1;b<=N;b++){
      u128 Tb=(u128)b*(b+1)/2;
      if(issq(Ta*Tb+1)){
        #pragma omp critical
        printf("%ld %ld\n",a,b);
      }
    }
  }
  return 0; }

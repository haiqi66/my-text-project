#include<stdio.h>
#define N 20
long long factorial(int n){
    if(n==1 || n==0){
        return 1;
    }
    else {
        return factorial(n-1)*n;
    }
}
   int main(void){
    int cnt=1;
    long long  total=0;
    int sign =1;
    for(cnt =1;cnt<=N;cnt++){
        total=total+sign*factorial(cnt);
        sign =-sign;
    }
printf("%lld\n",total);
    return 0;
   }
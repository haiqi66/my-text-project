#include<stdio.h>
int main(void){
long long factorial=1;
long long total =0;
int n=20;
int sign=1;
for(int i=1;i<=n;i++){
factorial=factorial*i;
total = total+sign*factorial;
sign=-sign;
}
printf("%lld\n",total);
    return 0;
}
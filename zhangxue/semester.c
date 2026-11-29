#include<stdio.h>
#include<stdlib.h>
float ave(float sorce[],int n){
float final;
float total=0;
int i=0;
int max=0;
int min=0;
for(i=1;i<n;i++){
    
    if(sorce[i]>=sorce[max]){
        max=i;
    }
    
    if(sorce[i]<sorce[min]){
        min=i;
    }
}
for(i=0;i<n;i++){
    total =total + sorce[i];
}
final=(total-sorce[min]-sorce[max])/(n-2);

    return final;
}
int main(){
int i,j;
printf("put the number of people");
scanf("%d",&i);
float *sorce;
sorce=(float*)malloc(i*sizeof(float));
for(j=0;j<i;j++){
    scanf("%f",&sorce[j]);
}
printf("%f\n",ave (sorce,i));
free(sorce);
    return 0;
}
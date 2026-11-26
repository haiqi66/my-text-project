#include<stdio.h>
#define size 4
int main(){
    char p[size];
    int i,j;
    
    char temp;
    for(i=0;i<size;i++){
        scanf(" %c",&p[i]);
    }
    for(i=0;i<size-1;i++){//核心所在是在第每一次循环的时候在该循环中再加上一次循环。这样可以保证前面排的序不乱。
        for(j=0;j<i+1;j++){//j<i+1 equall j<size-1-i;
            if(p[j]>p[j+1]){
                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
    for(i=0;i<size;i++){
        printf("%c\n",p[i]);

    }
        
    return 0;
}
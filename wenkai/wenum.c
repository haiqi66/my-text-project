#include<stdio.h>
// const int red = 0;
// const int yellow = 1;
// const int green = 2;
enum COLOR{RED,YELLOW,GREEN,NumCOLORS};//这是枚举REN =0,YELLOW=1,GREEN=2
//enum 枚举类型名字{名字0，  名字n}；枚举的类型名字通常不真的使用，要用的是{}内的名字，它们的类型是int，值依次从0到n。
//同时甚至可以使{}内元素的值随意，如{RED =1,YELLOW,GREEN=5}这里YELLOW=2
int main(int argc,char const *argv[]){
    int color =-1;
    char *ColorNames[NumCOLORS]={
        "red","yellow","green",
    };
    char *colorName =NULL;
    printf("shuriu");
    scanf("%d",&color);
    if(color>=0 && color<NumCOLORS){
        colorName=ColorNames[color];
    }else{
        colorName="unknown";
    }
    printf("it is:%s\n",colorName);
    return 0;  
}
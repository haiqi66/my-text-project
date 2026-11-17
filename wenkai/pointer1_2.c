#include<stdio.h>
int main(){//::*p在定义时应给其赋值如NULL；且赋值时要写成*p=&s；的形式，（但当s为数组时，只要写数组名称即可）
    char ac[]={0,1,2,3,4,5,6,7,8,9};
    char *p = ac;  
    char *p1 = &ac[5];
    printf("p = %p\n",p);
    printf("p+1=%p\n",p+1);
    printf("p1-p=%ld\n",p1-p);
    //*p->ac[0];
    *(p+1)=ac[1];
    //*(p+n)<->ac[n]. 
    printf("*p(p+1)=%d\n",*(p+1));
    int  ac1[]={0,1,2,3,4,5,6,7,8,9};
    int  *q = ac1;//sizeof(int)==4;
    int  *q1 = &ac1[6];
    printf("p = %p\n",q);
    printf("*(q+2)=%d\n",*(q+2));
    printf("p+1=%p\n",q+1);
    printf("q1-q=%ld\n",q1-q);
    
    return 0;
}
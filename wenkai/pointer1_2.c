#include<stdio.h>
int main(){
    char ac[]={0,1,2,3,4,5,6,7,8,9};
    char *p = ac;  //sizeof(char)==1;
    printf("p = %p\n",p);//这个%p用于打印指针地址
    printf("p+1=%p\n",p+1);
    //*p->ac[0];
    *(p+1)=ac[1];
    //*(p+n)<->ac[n].    <-> symbol equal ;
    printf("*p(p+1)=%d\n",*(p+1));
    int  ac1[]={0,1,2,3,4,5,6,7,8,9};
    int  *p1 = ac1;//sizeof(int)==4;
    printf("p = %p\n",p1);
    printf("%d\n",*(p1+2));
    printf("p+1=%p\n",p1+1);//这里的+1是在：p的地址上加上sizeof（类型）
    
    return 0;
}
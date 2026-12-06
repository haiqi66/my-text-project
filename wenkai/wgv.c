#include<stdio.h>
int push(int a,int b){
    return a+b;
}
int minus(int a,int b){
    return a-b;
}
void f(int i){
    printf("int f(),%d\n",i);
}
void g(int i){
    printf("int g(),%d\n",i);
}
void h(int i){
    printf("int h(),%d\n",i);
}/*这里的void （*f）（int）的目的是为了指向所有与它形式类似的函数，我们
甚至可以将其看作“模糊搜索”   */
void cal(int (*f)(int,int)){//f是一个指针，指向形如void函数名（int）的函数
printf("%d\n",(*f)(2,3));
}
int main(void){
    int i;

    void (*fa[])(int)={f,g,h};//这里用*fa[]是为了让它能够包含f，g，h函数（单纯的fa[]仅能包含字符）
    scanf("%d",&i);
    if(i>=0 && i<=sizeof(fa)/sizeof(fa[0])){
        (*fa[i])(0);
        cal(push);
        cal(minus);

    }
    return 0;
}
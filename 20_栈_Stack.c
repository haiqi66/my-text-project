#include<stdio.h>
#define MASIZE 10
typedef int ElemType;//3.那为何同样的表达式有不同的意义：这主要是他们所处的环境不同，
//4.在定义函数时使用被认为是要求传入变量，这个变量为了能够被该函数修改，所以必须要给函数它的地址，这就是为什么
//5.在main里用&s；
//6.而在main里使用则是被看成自己假设了一个变量，这个变量没有指向的地方，自然会报错
typedef struct 
{ElemType date[MASIZE];
    int top;
}Stack;
void InitStack(Stack *s){//2.这里用*是因为要接受s的地址，从而使s指向的值能够不仅仅在该函数内改变
    s->top = -1;

}
int IsEmpty(Stack *s){
    if(s->top == 0){
        return 1;
    }else{
        return 0;
    }
}
int main(){
Stack s;//1.这里不要写成Stack *s；因为这里的*s被认为是一个指针，
InitStack(&s);
if(IsEmpty(&s)){
    printf("empty\n");
}

    return 0;
}
#include<stdio.h>
#define MASIZE 10
typedef int ElemType;/*这里是将所以的ElemType看成int类型，目的是为了方便后期更改类型。*/
//3.那为何同样的表达式有不同的意义：这主要是他们所处的环境不同，
//4.在定义函数时使用被认为是要求传入变量，这个变量为了能够被该函数修改，所以必须要给函数它的地址，这就是为什么
//5.在main里用&s；
//6.而在main里使用则是被看成自己假设了一个变量，这个变量没有指向的地方，自然会报错
typedef struct 
{ElemType date[MASIZE];
    int top;//2.1；这里的top用于保存当前栈顶元素的下标
}Stack;
//初始化栈
void InitStack(Stack *s){//2.这里用*是因为要接受s的地址，从而使s指向的值能够不仅仅在该函数内改变
    s->top = -1;//2.2 空栈使栈顶指针保存为-1；
}
int IsEmpty(Stack *s){
    if(s->top == -1){
        return 1;
    }else{
        return 0;
    }
}
int IsFull(Stack *s){
    if (s->top == MASIZE -1)
    {
        return 1;
    }else{
        return 0;
    }
    
}
int Pop(Stack *s){
    if (IsEmpty(s)){
        printf("there is no thing in the stack.\n");
    }
    int value= s->date[s->top];
    s->top --;
    return value;
}  
int Peek(Stack *s,int *p){
    if(IsEmpty(s)){
        printf("there is no thing in the stack.\n");
        return -1;
    }
    *p=s->date[s->top];
   return 0;
}

void Push(Stack *s,int value){
    if(IsFull(s)){
        printf("there is no more space for another thing.\n");
        return -1;
    }
   s->top++;
    s->date[s->top] = value;
    
    
}
int main(){
    
Stack s1;//1.这里不要写成Stack *s；因为这里的*s被认为是一个指针，
InitStack(&s1);
Push(&s1,10);
Push(&s1,20);
Push(&s1,30);
Push(&s1,40);
int tp;
printf("begin pop the elment.\n");
for(int i=0;i<4;i++){     
    printf("pop = %d\n",Pop(&s1)); 
}
    return 0;
}
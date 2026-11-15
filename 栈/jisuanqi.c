#include<stdio.h>
#define MAX_SIZE 100
typedef struct 
{int data[MAX_SIZE];
    int top;
}Stack;
void initStack(Stack *s){
    s->top = -1;
}
void push(Stack *s,int value){
if(s->top >= MAX_SIZE-1){
    printf("error");
}
s->top++;
s->data[s->top] = value ;
}
int pop(Stack *s){
    if(s->top == -1){
        printf("error");
        return -9999;
    }
    int value = s->data[s->top];
    s->top--;
    return value;
}

int main(){
    Stack my;
    initStack(&my);
    int n=4;
    for(int i=0;i<n;i++){
        int temp;
        scanf("%d",&temp);
        push(&my,temp);


    }
     for(int i=0;i<n;i++){
        int val = pop(&my);
        printf("%d ",val);
     }



    return 0;
}
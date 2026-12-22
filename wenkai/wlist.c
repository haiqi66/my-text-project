#include<stdio.h>
#include<stdlib.h>
#define MAX 20
typedef struct {
    int data[MAX];
    int top;
}Stack;
void init(Stack *s){
    s->top=-1;

}
int stackisempty(Stack *s){
    return s->top==-1;
}
int stackisfull(Stack *s){
    return s->top==MAX-1;
}


void push(Stack *s,int x){
    s->top++;
    s->data[s->top]=x;
}
void pop(Stack *s,int *out){
   *out= s->data[s->top];

}
void pri(Stack *s){
    for(int i=0;i<s->top+1;i++){
        printf("%d ",s->data[i]);
    }

    printf("\n");
}
int main(){

    Stack *s=(Stack*)malloc(sizeof(Stack)*MAX);
    init(s);
    push (s,4);
    pri(s);
}
// #include<stdio.h>
// #include<string.h>
// int main(){

// printf("jfdisf");
        //     return 0;}
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
//#include "list.h" // 请不要删除，否则检查不通过
#define Stack_Size 50
typedef int ElemType ;
// typedef struct{
//     ElemType elem[Stack_Size];
//     int top;
// }Stack;
typedef struct{
    ElemType elem[Stack_Size];
    int top;
}Stack;

bool push(Stack* s, ElemType x){
    s->top ++;
    s->elem[s->top]=x;
    return true;
}
bool pop(Stack* s, ElemType *x){
    *x=s->elem[s->top];
    s->top--;
    return true;
}
void init_stack(Stack *S){
    S->top = -1;
}
int compute_reverse_polish_notation(char *str){
Stack s;
init_stack(&s);
char *token = strtok(str," \t\r\n");
while(token != NULL){
    if(strlen(token)>1 || (token[0]>='0' && token[0]<='9')){
        int num = atoi(token);
        push(&s,num);
        
    }
    else{
        int x,y;
        pop(&s,&x);
        pop(&s,&y);
        int result = 0;
        switch (token[0]){
            case '+':result = y+x;
            break;
            case '-': result=y-x;
            break;
            case '*':result =y*x;
            break;
            case '/':result =y/x;
            break;
            case '%':result = y%x;
            break;
            
                
                
            
        }
        push(&s,result);
    }
    token =strtok(NULL," \t\r\n");
    /* 重复执行部分 */
}
ElemType final;
pop(&s,&final);
return final;
}
int main(){
    char str[Stack_Size];
    if(fgets(str,Stack_Size,stdin)){
        int result = compute_reverse_polish_notation(str);
        printf("%d\n",result);
        
    }
    
    return 0;
}








#include<stdio.h>
#include<string.h>
#define CAP 256
typedef struct{
    char data[CAP];
    int elemSize;
    int top;
}GStack;
/*
    初始化栈：告诉栈"一格多大"，并把栈清空。
    s—— 要初始化的栈，传地址
    elemSize —— 每个元素占几字节，如 sizeof(int)=4、sizeof(double)=8
    用法：gs_init(&s, sizeof(int));
 */
void gs_init(GStack *s,int elemSize);
/*
    压栈：把 elem 指向的那 elemSize 个字节搬到栈顶。
    s—— 目标栈，传地址
    elem —— 要存的数据的地址，必须传地址（&a），不能传值（a）
    返回 —— 1 成功；0 栈满
    用法：int a = 10; gs_push(&s, &a);
 */
int gs_push(GStack *s,void *elem);
/*
    出栈：把栈顶的elemSize个字节搬到 out，并删除该元素。
    s——来源栈，传地址
    out —— 接收数据的变量地址，必须传地址（&got）
    返回 —— 1 成功；0 栈空
    注意：先 top-- 再取，因为 top 存的是"元素个数"
    用法：int got; gs_pop(&s, &got);
 */
int gs_pop(GStack *s,void *out);
void gs_init(GStack *s,int elemSize){
    s->elemSize=elemSize;
    s->top=0;
}
 int gs_push(GStack *s,void *elem){
        if(s->top * s->elemSize+s->elemSize>CAP){//这里加上s->elemSize的原因是为了确保可以加进去下一个值
            return 0;}
            memcpy(s->data + s->top *s->elemSize,elem,s->elemSize);
            s->top++;
            return 1;
    }
    int gs_pop(GStack *s,void *out){
        if(s->top==0){
            return 0;
        }
        s->top--;
        memcpy(out,s->data+s->top*s->elemSize,s->elemSize);//memcpy(目的地，来源，字符大小)
        return 1;
    }
int main(void){
GStack si, sd;
int a = 10, got_i;
double d = 3.14, got_d;
gs_init(&si, sizeof(int));       
gs_init(&sd, sizeof(double));    
gs_push(&si, &a);
gs_push(&sd, &d);
gs_pop(&si, &got_i);
gs_pop(&sd, &got_d);
printf("%d, %.2f\n", got_i, got_d);  
    return 0;
}
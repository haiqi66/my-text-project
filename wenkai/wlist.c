#include<stdio.h>
#include<stdlib.h>
#define MAX 100
typedef struct{
    int data[MAX];
    int front;
    int rear;
}Queue;
void init_queue(Queue *q){
    q->front=q->rear=0;

}
int isempty(Queue *q){
    return q->front==q->rear;
}
int isfull(Queue *q){
    return q->rear==MAX;
}
void en_queue(Queue *q,int x){
    if(isfull(q)){
        printf("it is full");
        return ;
    }
    q->data[q->rear]=x;
    q->rear++;
    printf("entry the queue success");
}
void de_queue(Queue *q,int *out){
    if(isempty(q)){
        printf("the queue is empty");
        return ;
    }
    *out =q->data[q->front];
    q->front++;

}
void pri(Queue *q){
    for(int i=q->front;i<q->rear;i++){
        printf("%d ",q->data[i]);
    }
    printf("\n");
}
#include<stdio.h>
#define MAX 5
typedef struct{
    int data[MAX];
    int front;//队头元素的下标
    int rear;//下个入队的下标(在没满时，这里rear指向的是空位)；
    int length;//元素个数
}SqQueue;
void queue_init(SqQueue *q){
    q->front=0;
    q->length=0;
    q->rear=0;
}
int queue_isempty(SqQueue *q){
    return q->length==0;
}
int queue_isfull(SqQueue *q){
    return q->rear==MAX;
}
int queue_length(SqQueue *q){
    return q->length;

}
int queue_enqueue(SqQueue *q,int value){
    if(queue_isfull(q)) {
        return 0;
        }
    q->data[q->rear]=value;
    q->rear=(q->rear+1)%MAX;
    q->length++;
    return 1;
}
int queue_dequeue(SqQueue *q,int *out){
    if(queue_isempty(q))return 0;
   if(out!=NULL) *out=q->data[q->front];
    q->front=(q->front+1)%MAX;
    q->length--;
    return 1;
}
int queue_peak_front(SqQueue *q,int *peak){
    if(queue_isempty(q))return 0;
    if(peak!=NULL){
        *peak=q->data[q->front];
        return 1;
    }
}
int queue_find(SqQueue *q,int value){
    if(queue_isempty(q))return 0;
    for(int i=0;i<q->length;i++){
        if(q->data[i]==value);
        return 1;

    }
}
int queue_insert(SqQueue *q,int index,int value){
    if(index<0||index>q->length)return 0;
    q->data[index]=value;
    return 1;
}
void queue_print(SqQueue *q){
    for(int i=0;i<q->length;i++){
        printf("%d",q->data[i]);
    }
    printf("\n");
}

int main(void){
    SqQueue q;
    queue_init (&q);
    for(int i=0;i<MAX;i++){
    queue_enqueue(&q,i+2);
    }
   printf("the length is %d\n",queue_length(&q));
    int v;
   printf("the front`s value is %d\n",queue_dequeue(&q,&v));
    queue_print(&q);
    int s=2;
    if(queue_find(&q,s)){
        printf("find it!\n");

    }
    else{
        printf("not find\n");
    }
    queue_insert(&q,3,8);
    printf("after the insert\n");
    queue_print(&q);
    return 0;
}
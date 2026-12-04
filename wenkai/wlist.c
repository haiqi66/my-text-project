#include<stdio.h>
#include<stdlib.h>

typedef struct _node{//链表
    int value;
    struct _node *next;//这里用struct _node 是因为下一给结构也包含着指针和数据
   //（至于不用Node是因为此时Node还未被定义）
    //node是节点的意思；
}Node;
typedef struct _list{
    Node* head;
    Node* tail;
}List;//List的作用是将链表便于管理
void add(List* pList,int number);
int main(int argc,const char* argv[]){
    Node* head=NULL;//指针定义即赋空，防止野指针乱串；
    List list;//这里是要真实的结构体对象，而不是地址
    list.head=list.tail=NULL;
int number;
list.head=NULL;
do{
    scanf("%d",&number);
    if(number!=-1){
    head = add(&list,number);
 
}
}while(number!=-1);
    return 0;
}
    //goal:add to linked-list;
void add(List* pList,int number){
Node *p;
p=(Node*)malloc(sizeof(Node));//将p指向所申请的内存；
p->value=number;
p->next=NULL;//这里的next即为指针
//find the last
Node *last=pList->head;
if(last!=NULL){
while (last->next){//如果last的指针不为空
    last=last->next;//让last指向下个节点
}
last->next=p;//将last的next指针指向新节点p，完成尾插入。
//尾插入：每次输入的number都会给p->value;同时p->next始终保持NULL；使输入的值能不停地连接在链表末尾
}else {
    pList->head=p;}
}
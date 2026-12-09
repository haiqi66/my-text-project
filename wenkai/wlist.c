#include<stdio.h>
#include<stdlib.h>
/*链表可以看成将内存中一块块小地方通过next指针串联起来
每个当前的Node *p指的不过是一块小地方，不像我们具有全局的眼界。
注意：：：在free(p)所指向的当前的那个小地方时，释放的时当前节点
所占的内存，而不时p与当前节点的连接，（若p，q同时指向某一节点
一旦free（p），p和q就悬空了，）
*/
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
void print(List* list);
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
   print(&list);//即使第18行用的不是指针list，但这里传list的地址可以减少复制的字节
   scanf("%d",&number);
   Node *p;
   int isFound=0;
   for(p=list.head;p;p->next){
    if(p->value==number){
        printf("find it");
        isFound=1;
        break;//注：break在嵌套循环中只跳出内层（break跳出switch或当前循环，return跳出整个函数）
    }
   }
   if(!isFound){//这里的isFound是将真假颠倒，如isFound=1（为真）这里的！isFound就为假。
    print("not find it");
   }
   Node *q;
   for(q=NULL,p=list.head;p;q=p,p->next){//但你使用->时，你需要提前判断是否为空！！！！！！！！
    if(p->value==number){//这里的p->value是安全的，因为循环中有p为空就不能进入的条件
        if(q){//这里是为了防止q为NULL，所做的应对
        q->next=p->next;}
        else{
            list.head=p->next;
        }
        free(p);
        break;
    }
}/*删除整个链表*/
for(p=head;p;p=q){
    q=p->next;
    free(p);
}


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
void print(List* list){
      Node *p;
    for(p=list->head;p;p->next){
        printf("%d\t",p->value);
    }
    printf("\n");
}


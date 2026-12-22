//链表
#include<stdio.h>
#include<stdlib.h>
typedef struct Node{
    int data;
    struct Node *next;
}Node;
Node* createnode(int data){
    Node *newnode=(Node *)malloc(sizeof(Node));
    if(newnode==NULL){
        printf("false");
        exit(1);
    }
    newnode->data=data;
    newnode->next=NULL;
}
void insert(Node **head,int data){
    Node *newnode=createnode(data);
    if(*head==NULL){
        *head=newnode;
        return ;
    }
    Node *s=*head;
    while(s->next!=NULL){
        s=s->next;

    }
    s->next=newnode;
}
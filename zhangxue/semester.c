#include<stdio.h>
#define MAXSIZE 10
typedef int ElemType;
typedef struct{
    ElemType data[MAXSIZE];
    int length;
}Sqlist;
void Init_Sqlist(Sqlist *s){
    s->length=0;
}
int seq_get(Sqlist *s,int index,int *out){
    if(index<0 || index>=MAXSIZE){
        return false;
    }
    else{
        *out=s->data[index];
    }
    return 1;
}
int seq_set(Sqlist *s,int index,int value){
    if(index<0||index>=MAXSIZE){
        return false;
    }
    s->data[index]=value;
    return 1;
}
int seq_insert(Sqlist *s,int index,int value){
    if(index<0||index>=s->length){
        return false;
    }
    if(s->length>=MAXSIZE){
        return false;
    }
    int i,temp,tep;
    temp=s->data[index];
    s->data[index]=value;
    for(i=index;i<s->length;i++){
        tep=s->data[i+1];
        s->data[i+1]=temp;
        temp=tep;
    }
    s->length++;
    return 1;
}
int seq_dele(Sqlist *s,int index,int *out){
    if(index<0||index>s->length) return false;
    if(out!=NULL) *out=s->data[index];
    int i;
    for(i=index;i<s->length-1;i++){
        s->data[i]=s->data[i+1];
    }
    s->length--;
    return 1;
}
int seq_push_back(Sqlist *s,int value){
    return seq_insert(s,s->length,value);
}
int seq_pop_back(Sqlist *s,int *out){
    if(s->length==0) return 0;
    return seq_dele(s,s->length-1,out);

}
int seq_find(const Sqlist *s,int value){
    int i;
    for(i=0;i<s->length;i++){
        if(s->data[i]==value){
            return i;
        }  
    }
    return false;
}
void seq_print(const Sqlist *s){
    int i=0;
    for(i=0;i<s->length;i++){
        printf("%d",s->data[i]);
    }
    printf("\n");
}
int main(){
    Sqlist s;
    Init_Sqlist(&s);
    for(int i=0;i<=6;i++){
        seq_push_back(&s,i*10);
    }
    seq_print(&s);
    seq_insert(&s,2,99);
    seq_print(&s);
    printf("%s\n",seq_push_back(&s,70)?"success":"false");
    seq_print(&s);
    int v;
    seq_dele(&s,4,&v);
    seq_pop_back(&s,&v);
    printf("%d\n",v);
    return 0;
}
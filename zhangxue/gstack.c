#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    void* pBase;      // 栈底：malloc 分配的起始地址
    void* pTop;       // 栈顶指针：指向下一个可写位置
    int elementSize;  // 单个元素字节数（决定"泛型"）
    int stackSize;    // 栈容量：最多存多少个元素
} Stack;
/* 计算当前元素个数;s无效或未初始化时返回 0 */
static int StackCount(const Stack* s) ;
    /*
 * 初始化栈
 * s           : 待初始化的栈变量（如 Stack st; 传 &st）
 * elementSize : 单个元素字节数，如 sizeof(int)
 * capacity    : 栈容量（元素个数）
 * 返回         : 0 成功；-1 失败（参数非法或内存不足）
 */
int StackInit(Stack* s, int elementSize, int capacity) ;
/* 销毁栈：释放内存并清零字段，避免野指针 */
void StackDestroy(Stack* s); 
/* 栈空返回 1，否则 0 */
int StackEmpty(const Stack* s);
/* 返回当前栈内元素个数 */
int StackSize(const Stack* s);
/*
 * 入栈：把 elem 指向的一个元素拷到栈顶，pTop 后移一格
 * 返回：0 成功；-1 失败（栈满或参数非法）
 */
int StackPush(Stack* s, const void* elem);
/*
 * 出栈：pTop 回退一格，元素拷到 out
 * out: 接收元素的缓冲区；传 NULL 表示只弹出不保存
 * 返回: 0 成功；-1 失败（栈空）
 */
int StackPop(Stack* s, void* out);
/*
 * 读栈顶只拷贝不弹出，pTop 不动
 * 返回：0成功；-1失败（栈空或 out 为 NULL）
 */
int StackTop(const Stack* s, void* out);


/*计算当前元素个数；s无效或未初始化时返回0*/
static int StackCount(const Stack* s) {
    if (!s || s->elementSize <= 0 || !s->pBase) {
        return 0;
    }
    return (int)(((char*)s->pTop - (char*)s->pBase) / s->elementSize);
}
/*
 * 初始化栈
 * s:待初始化的栈变量（如Stack st;传&st）
 * elementSize :字节的大小
 * capacity: 栈容量
 * 返回: 0 成功；-1失败（参数非法或内存不足）
 */
int StackInit(Stack* s, int elementSize, int capacity) {
    if (!s || elementSize <= 0 || capacity <= 0) {
        return -1;
    }
    s->pBase = malloc((unsigned)elementSize * capacity);
    if (!s->pBase) {
        return -1;
    }               // malloc 失败
    s->pTop=s->pBase;                 
    s->elementSize=elementSize;
    s->stackSize=capacity;
    return 0;
}
/* 销毁栈：释放内存并清零字段，避免野指针 */
void StackDestroy(Stack* s) {
    if (!s) return;
    free(s->pBase);
    s->pBase=s->pTop=NULL;
    s->elementSize= s->stackSize=0;
}

/* 栈空返回1,否则 0 */
int StackEmpty(const Stack* s) {
    return StackCount(s)==0;
}

/* 栈满返回 1，否则 0；s 为 NULL 时按"满"处理 */
int StackFull(const Stack* s) {
    return s && StackCount(s) >= s->stackSize;
}
/*返回当前栈内元素个数*/
int StackSize(const Stack* s) {
    return StackCount(s);
}
/* 入栈：把 elem 指向的一个元素拷到栈顶，pTop 后移一格返回：0 成功；-1 失败*/
int StackPush(Stack* s,const void* elem) {
    if (!s || !elem || StackFull(s)) return -1;
    memcpy(s->pTop, elem, (unsigned)s->elementSize);
    // void* 不能做指针运算，先转 char* 再按字节偏移
    s->pTop = (char*)s->pTop + s->elementSize;
    return 0;
}
/*
 * 出栈pTop回退一格，元素拷到out，他是接收元素的缓冲区；传 NULL 表示只弹出不保存
 * 返回:0成功；-1 失败（栈空）
 */
int StackPop(Stack* s, void* out) {
    if (StackEmpty(s)) return -1;
    s->pTop = (char*)s->pTop - s->elementSize;
    if (out) memcpy(out, s->pTop, (unsigned)s->elementSize);
    return 0;
}

/*
 * 读栈顶：只拷贝不弹出，pTop 不动
 * 返回：0 成功；-1 失败（栈空或 out 为 NULL）
 */
int StackTop(const Stack* s, void* out) {
    if (StackEmpty(s) || !out) return -1;
    memcpy(out, (char*)s->pTop - s->elementSize, (size_t)s->elementSize);
    return 0;
}

int main(void) {
    Stack st;
    if (StackInit(&st, sizeof(int), 5) != 0){
        return 1;
    }

    for (int i = 1; i <= 5; ++i) {
        StackPush(&st, &i);
    }

    int x;
    while (StackPop(&st, &x) == 0) {
        printf("%d ", x);
    }
    printf("\n");

    StackDestroy(&st);
    return 0;
}

#include <stdio.h>
#define MAX 100

typedef struct {
    int data[MAX];
    int length;      
} SqList;

void init(SqList *L) { L->length = 0; }

// 在下标 i 处插入 e（i 从 0 开始）
int insert(SqList *L, int i, int e) {
    if (L->length == MAX || i < 0 || i > L->length) return 0;
    for (int j = L->length; j > i; j--)
        L->data[j] = L->data[j - 1];   // 从后往前搬
    L->data[i] = e;
    L->length++;
    return 1;
}

// 删除下标 i 的元素，用 e 带回
int del(SqList *L, int i, int *e) {
    if (i < 0 || i >= L->length) return 0;
    *e = L->data[i];
    for (int j = i; j < L->length - 1; j++)
        L->data[j] = L->data[j + 1];   // 从前往后补
    L->length--;
    return 1;
}

int find(SqList *L, int e) {           // 返回下标，找不到 -1
    for (int i = 0; i < L->length; i++)
        if (L->data[i] == e) return i;
    return -1;
}

void print(SqList *L) {
    for (int i = 0; i < L->length; i++)
        printf("%d ", L->data[i]);
    printf("\nlength=%d\n", L->length);
}
int insert(SqList *L, int i, int e) {
    if (L->length == MAX || i < 0 || i > L->length) return 0;

    for (int j = L->length; j > i; j--)
        L->data[j] = L->data[j - 1];   // 循环里只搬数据，不碰 length

    L->data[i] = e;
    L->length++;                       // 循环结束后，执行一次
    return 1;
}
typedef int ElemType;

void odd_even(SeqList *L) {
    int i = 0, j = 0;                 // j: 下一个奇数该放的位置

    while (i <= L->last) {
        if (L->elem[i] % 2 != 0) {    // 是奇数（负数也成立）
            ElemType t = L->elem[i];
            L->elem[i] = L->elem[j];
            L->elem[j] = t;
            j++;                       // 奇数区扩大一格
        }
        i++;                           // i 无条件前进
    }
}
void del_dupnum(SeqList *L) {
    int k = 0;                       // k：已保留区的最后一个下标
    if (L->last <= 0) return;        // 空表或只有一个元素

    for (int i = 1; i <= L->last; i++) {
        if (L->elem[i] != L->elem[k]) {   // 非递减 ⇒ 只需和已保留的最后一个比
            L->elem[++k] = L->elem[i];    // 新值：先扩一位，再写入
        }
    }
    L->last = k;                     // 有效长度变了，尾部残留逻辑上已删除
}
void del_x2y(SeqList *L, ElemType x, ElemType y) {
    int k = -1;                      // k：已保留区的最后一个下标

    for (int i = 0; i <= L->last; i++) {
        if (L->elem[i] < x || L->elem[i] > y) {   // 区间外 → 保留
            L->elem[++k] = L->elem[i];            // 原地向前压缩
        }
    }
    L->last = k;                     // 尾部残留不管，逻辑上已删除
}

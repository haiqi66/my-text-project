#include <stdio.h>
#include <stdlib.h>

/* ========== 链表部分 ========== */

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* 创建新节点 */
Node *node_create(int data) {
    Node *p = malloc(sizeof(Node));
    if (!p) {
        fprintf(stderr, "内存分配失败\n");//C语言中的stdin，stdou，stderr为三个标准流。
        //其中分别为标准输入/输出/错误。
        exit(1);
    }
    p->data = data;
    p->next = NULL;
    return p;
}

/* 尾插 */
void list_append(Node **head, int data) {
    Node *p = node_create(data);
    if (*head == NULL) {
        *head = p;
        return;
    }
    Node *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = p;
}

/* 按值删除第一个匹配节点，返回 1 成功，返回0为未找到 */
int list_remove(Node **head, int data) {
    Node *cur = *head, *prev = NULL;
    while (cur) {
        if (cur->data == data) {
            if (prev) prev->next = cur->next;
            else      *head = cur->next;
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

void list_print(const Node *head) {
    for (const Node *p = head; p; p = p->next)
        printf("%d%s", p->data, p->next ? " -> " : " -> NULL\n");
    if (!head) printf("NULL\n");
}

void list_destroy(Node **head) {
    Node *cur = *head;
    while (cur) {
        Node *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    *head = NULL;
}

/* ========== 栈部分（复用链表节点） ========== */

typedef struct {
    Node *top;   /* 栈顶即链表头 */
    int size;
} Stack;

void stack_init(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

/* 入栈：头插 O(1) */
void stack_push(Stack *s, int data) {
    Node *p = node_create(data);
    p->next = s->top;
    s->top = p;
    s->size++;
}

/* 出栈：删头 O(1)，返回 1 成功 / 0 栈空 */
int stack_pop(Stack *s, int *out) {
    if (!s->top) return 0;
    Node *p = s->top;
    if (out) *out = p->data;
    s->top = p->next;
    free(p);
    s->size--;
    return 1;
}

/* 看栈顶 */
int stack_peek(const Stack *s, int *out) {
    if (!s->top) return 0;
    if (out) *out = s->top->data;
    return 1;
}

int stack_is_empty(const Stack *s) { return s->top == NULL; }

void stack_print(const Stack *s) {
    printf("栈(顶->底): ");
    for (const Node *p = s->top; p; p = p->next)
        printf("%d ", p->data);
    printf("| size=%d\n", s->size);
}

void stack_destroy(Stack *s) {
    int tmp;
    while (stack_pop(s, &tmp));
}

/* ========== 测试 ========== */

int main(void) {
    /* 链表测试 */
    Node *list = NULL;
    list_append(&list, 10);
    list_append(&list, 20);
    list_append(&list, 30);
    printf("链表: ");
    list_print(list);
    list_remove(&list, 20);
    printf("删除20后: ");
    list_print(list);
    list_destroy(&list);

    printf("\n");

    /* 栈测试 */
    Stack s;
    stack_init(&s);
    stack_push(&s, 1);
    stack_push(&s, 2);
    stack_push(&s, 3);
    stack_print(&s);          /* 3 2 1 */

    int v;
    stack_peek(&s, &v);
    printf("栈顶: %d\n", v);  /* 3 */

    stack_pop(&s, &v);
    printf("弹出: %d\n", v);  /* 3 */
    stack_print(&s);          /* 2 1 */

    stack_destroy(&s);
    printf("栈空? %s\n", stack_is_empty(&s) ? "是" : "否");
    return 0;
}

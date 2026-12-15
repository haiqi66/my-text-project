/*关键：我们可以将链表看成一艘艘小船，每个船只有一根（注意：即使在插入等操作时也只有一根绳子）
这些船都飘流在海里，只要绳子一断，就找不到船了，只有头节点是连在岸上的，其他都是一个个依附于它的
而每个L->next可以被看成顺着绳子向下一艘船前进。为了消除头节点的特殊性，我们通常不在头节点的data里放值。
那我们的插入，删除等操作不过是将拉来拉走一艘船罢了。（每根船只有一根绳哦，头节点除外）因而即使是头节点的插入，
也是插在头节点的后面（要记住：头节点永远在最前面）。
而L->next可以在某些程度上代表绳子，L->next既可以通往下一艘船，还可以重新绑定船。在插入同经常同时使用这两种作用。
注意这里的L->next才算第一个节点，遍历就从这开始。（L是哑节点）

*/
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;
/* 创建新节点 */
Node *node_create(int data) {
    Node *p = malloc(sizeof(Node));
    if (!p) {
      fprintf(stderr, "内存分配失败\n");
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
    while (cur->next){
         cur = cur->next;
    }
    cur->next = p;
}
/* 按值删除第一个匹配节点，返回 1 成功，返回0为未找到 */
int list_remove(Node **head, int data) {
    Node *cur = *head, *prev = NULL;
    while (cur) {
        if (cur->data==data) {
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
    Stack s;
    stack_init(&s);
    stack_push(&s, 1);
    stack_push(&s, 2);
    stack_push(&s, 3);
    stack_print(&s);       
    int v;
    stack_peek(&s, &v);
    printf("栈顶: %d\n", v); 
    stack_pop(&s, &v);
    printf("弹出: %d\n", v);
    stack_print(&s); 
    stack_destroy(&s);
    printf("栈空? %s\n", stack_is_empty(&s) ? "是" : "否");
    return 0;
}

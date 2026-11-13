#include <stdio.h>

typedef struct {
    int n[100];
    int top;
} Stack;

/* 传地址：改的是 main 里那一块 */
void push(Stack *s, int x)
{
    printf("    push : addr=%p  top before=%d\n", (void *)s, s->top);
    s->n[s->top] = x;
    s->top = s->top + 1;
    printf("    push : top after =%d\n", s->top);
}

/* 另一个函数，也传同一个地址 */
void peek(Stack *s)
{
    printf("    peek : addr=%p  top=%d  top value=%d\n",
           (void *)s, s->top, s->n[s->top - 1]);
}

/* 不传地址：拿到的是复印件 */
void push_wrong(Stack s, int x)
{
    printf("    wrong: addr=%p  (different!)\n", (void *)&s);
    s.n[s.top] = x;
    s.top = s.top + 1;
}

int main(void)
{
    Stack st;
    st.top = 0;

    printf("main : st addr=%p  top=%d\n", (void *)&st, st.top);

    printf("-- 1. push(&st, 11)\n");
    push(&st, 11);
    printf("main : top=%d\n", st.top);

    printf("-- 2. push(&st, 22)\n");
    push(&st, 22);
    printf("main : top=%d\n", st.top);

    printf("-- 3. peek(&st)  another function\n");
    peek(&st);

    printf("-- 4. push_wrong(st, 33)  NO ampersand\n");
    push_wrong(st, 33);
    printf("main : top=%d  unchanged\n", st.top);

    return 0;
}

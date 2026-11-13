#include <stdio.h>

/* 一个只有一个成员的盒子，方便和 05 题的普通 int 对比 */
typedef struct {
    int top;
} Box;

void wrong(Box b)    { b.top = 99; }       /* 传复印件，改了也白改 */
void right(Box *b)   { b->top = 99; }     /* 传地址，改到原件 */
void right2(Box *b)  { (*b).top = 88; }   /* 和 b->top 完全一样 */

int main(void)
{
    Box x;
    x.top = 1;

    printf("1. start       top = %d\n", x.top);
    wrong(x);
    printf("2. wrong(x)    top = %d   (no change)\n", x.top);
    right(&x);
    printf("3. right(&x)   top = %d   (changed!)\n", x.top);
    right2(&x);
    printf("4. right2(&x)  top = %d   (changed again)\n", x.top);

    return 0;
}

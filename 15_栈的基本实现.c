/*
 * 练习 15：栈的基本实现 ⭐⭐
 * ============================
 * 栈（Stack）是一种"后进先出"（LIFO）的数据结构：只能从同一端进出。
 *
 *     压栈 push(x)   把 x 放到栈顶
 *     出栈 pop()     取出并删除栈顶元素
 *     栈顶 peek()    看栈顶是谁但不拿走
 *     判空 isEmpty() 栈里还有没有元素
 *
 * 本题要求：把栈的四个操作封装成函数，然后做一个简单的菜单程序。
 *
 * ---------------------------------------------------------------
 * 核心概念（看不懂就看这里）：
 *
 *   typedef struct {
 *       int  data[MAXSIZE];   <- 数组，存真正的数据
 *       int  top;             <- 栈顶指针
 *   } Stack;
 *
 *   top 的含义是"栈里现在有几个元素"：
 *       top = 0  ->  空栈，没有栈顶元素
 *       top = 1  ->  有一个元素，栈顶是 data[0]
 *       top = 5  ->  有五个元素，栈顶是 data[4]
 *
 *   ⚠️ 陷阱：栈顶元素是 data[top-1]，不是 data[top]！
 *      因为 top 是"下一个空位置"，同时也是元素个数。
 *
 *   画个图（top=3 时）：
 *
 *       data[0] |  11  |   <- 最先压入的
 *       data[1] |  22  |
 *       data[2] |  33  |   <- 栈顶！这里正好是 data[top-1] = data[2]
 *       data[3] | 空   |   <- top=3 指向这里，下一个元素放这儿
 *
 * 运行示例：
 *   请选择操作：1=压栈 2=出栈 3=查看栈顶 4=清空 0=退出
 *   你的选择：1
 *   请输入要压入的整数：11
 *   压栈成功，当前栈顶是 11
 *
 * 提示分三档：
 *   【方向】先想清楚：栈顶元素存在哪个下标？什么时候算栈满/栈空？
 *   【思路】四个函数，每个函数三五行
 *   【伪代码】见文件末尾
 */
#include <stdio.h>

#define MAXSIZE 100//s->top是用于对想要进行操作的格子里的数据进行一些操作；


typedef struct 
{int n[MAXSIZE];
    int top;
    
}Stack;




/* ---------- 操作 1：初始化 ---------- */
/* 把栈清空，top 置 0 */

static void stack_init(Stack *s)
{s->top=0;
    /* TODO */
}


/* ---------- 操作 2：判空 ---------- */
/* 栈里没有元素时返回 1，有元素返回 0 */

static int stack_isEmpty(const Stack *s)
{if(s->top==0){
    return 1;
}
else{
    return 0;
}
    /* TODO
     * 提示：栈空的条件是 top 等于多少？ */
}


/* ---------- 操作 3：压栈 ---------- */
/*
 * 把 x 放到栈顶。
 * 成功返回 1，栈满返回 0。
 *
 * 步骤：
 *   1. 先检查栈满没满（top >= MAXSIZE 就是满了）
 *   2. 把 x 存进 data[top]
 *   3. top 加一
 */

static int stack_push(Stack *s, int x)
{if(s->top>=MAXSIZE){
    return 0;
}
s->n[s->top]=x;
s->top++;

    /* TODO */
}


/* ---------- 操作 4：出栈 ---------- */
/*
 * 取出并删除栈顶元素，通过出参 *out 返回给调用者。
 * 成功返回 1，栈空返回 0。
 *
 * 步骤：
 *   1. 先检查栈空没空
 *   2. top 减一
 *   3. 把 data[top] 存进 *out
 *
 * 为什么先减 top 再取 data[top]？
 *   因为减完之后，top 就正好指向原来栈顶元素的位置。
 */

static int stack_pop(Stack *s, int *out)
{
    if(s->top-1==0){
        return 0;
    }
    s->top--;
    s->n[s->top]=x;
}


/* ---------- 操作 5：查看栈顶 ---------- */
/*
 * 通过出参 *out 返回栈顶元素，但不删除它。
 * 成功返回 1，栈空返回 0。
 *
 * ⚠️ 这里要用 data[top-1]，不是 data[top]！
 */

static int stack_peek(const Stack *s, int *out)
{if(s->top==0){
    return 0;
}
else{;
*out = s->n[s->top -1];
return 1;
}
    /* TODO */
}


/* ---------- 主函数：菜单程序 ---------- */

int main(void)
{
    Stack s;
    int choice, value;

    stack_init(&s);

    while (1) {
        printf("\n请选择操作：1=压栈 2=出栈 3=查看栈顶 4=清空 0=退出\n");
        printf("你的选择：");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        /* TODO: 用 if/else if 链处理五种选择：
             1 -> 读入一个整数，压栈，成功/失败都要提示
             2 -> 出栈，成功就打印弹出的值，失败提示"栈是空的"
             3 -> 查看栈顶，成功打印栈顶值，失败提示"栈是空的"
             4 -> 清空（重新 init）
             0 -> break 退出循环
        */
if()
    }

    return 0;
}

/*
 * 伪代码（实在想不出来再看）：
 *
 * typedef struct {
 *     int  data[MAXSIZE];
 *     int  top;
 * } Stack;
 *
 * void stack_init(Stack *s) {
 *     s->top = 0;
 * }
 *
 * int stack_isEmpty(const Stack *s) {
 *     return s->top == 0;
 * }
 *
 * int stack_push(Stack *s, int x) {
 *     if (s->top >= MAXSIZE) return 0;
 *     s->data[s->top] = x;
 *     s->top++;
 *     return 1;
 * }
 *
 * int stack_pop(Stack *s, int *out) {
 *     if (s->top == 0) return 0;
 *     s->top--;
 *     *out = s->data[s->top];
 *     return 1;
 * }
 *
 * int stack_peek(const Stack *s, int *out) {
 *     if (s->top == 0) return 0;
 *     *out = s->data[s->top - 1];
 *     return 1;
 * }
 *
 * ------------------------------------------------------------------
 * 进阶挑战（做完基本版再碰）：
 *   1. 加一个 stack_print()，把栈里所有元素从栈底到栈顶打印出来
 *   2. 加一个"求栈内元素和"的函数
 *   3. 思考：如果不用 top 指针，改用一个"从栈底往栈顶数"的设计，
 *      代码会怎么变？两种写法哪种更好？
 */

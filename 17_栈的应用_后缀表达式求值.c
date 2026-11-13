/*
 * 练习 17：栈的经典应用 —— 后缀表达式求值 ⭐⭐⭐⭐
 * ============================
 * 这道题会让你发现：栈不只能做括号匹配，
 * 它还能算表达式。而且比递归下降更好写。
 *
 * ---------------------------------------------------------------
 * 什么是后缀表达式（逆波兰表达式）？
 *
 *   普通写法叫中缀表达式：  3 + 4 * 5
 *   后缀表达式（把运算符放最后）：  3 4 5 * +
 *
 *   后缀表达式有个���大的好处：不需要括号，也不需要优先级规则！
 *   因为它已经把"谁先算"写死在顺序里了。
 *
 *   转换规则（人话版）：
 *     运算符左边有两个数 -> 写成 "数 数 运算符"
 *
 *   例子：
 *     3 + 4 * 5       ->  3 4 5 * +
 *     (3 + 4) * 5     ->  3 4 + 5 *
 *     2 * (3 + 4)     ->  2 3 4 + *
 *
 * ---------------------------------------------------------------
 * 怎么用栈求值？超简单：
 *
 *   从左到右扫后缀表达式：
 *     遇到数字   -> 压栈
 *     遇到运算符 -> 弹出两个数（先弹的是右操作数！），
 *                   算出结果压回栈
 *   扫完之后，栈里剩一个数，就是答案
 *
 *   演示 3 4 5 * +：
 *     扫到 3    -> 栈: [3]
 *     扫到 4    -> 栈: [3, 4]
 *     扫到 5    -> 栈: [3, 4, 5]
 *     扫到 *    -> 弹 5 和 4，算 4*5=20 压回 -> 栈: [3, 20]
 *     扫到 +    -> 弹 20 和 3，算 3+20=23 压回 -> 栈: [23]
 *     答案 = 23
 *
 * ⚠️⚠️⚠️ 最容易错的地方：
 *   弹栈时，先弹出来的是**右**操作数，后弹的是**左**操作数！
 *   减法和除法如果搞反，结果就错了。
 *     弹出顺序:  先 b (右), 后 a (左)
 *     计算:      a - b,  a / b
 *
 * ---------------------------------------------------------------
 * 本题分两问：
 *
 *   【第一问】已知后缀表达式字符串，直接求值
 *            输入示例: 3 4 5 * +
 *            输出示例: 23
 *
 *   【第二问】把中缀表达式转成后缀表达式（调度场法）
 *            输入示例: 3+4*5
 *            输出示例: 3 4 5 * +
 *
 * 第一问是基础，第二问才是精华。第二问的算法叫"调度场法"
 * （Shunting-yard），你之前那份 09 版计算器就用了它。
 *
 * 提示分三档：
 *   【方向】数字和运算符，处理方式完全不同
 *   【思路】第一问三步；第二问四步
 *   【伪代码】见文件末尾
 */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAXSIZE 100

/* ---------- 数值栈 ---------- */
typedef struct {
    double data[MAXSIZE];
    int    top;
} NumStack;

/* ---------- 运算符栈 ---------- */
typedef struct {
    char data[MAXSIZE];
    int  top;
} OpStack;


/* ============================================================
 *  【第一问】后缀表达式求值
 * ============================================================ */

/*
 * 计算后缀表达式。
 *
 * 输入：空格分隔的后缀表达式字符串，例如 "3 4 5 * +"
 * 返回：计算结果。遇到错误返回 0（并可以打印提示）
 *
 * 提示【思路】：
 *   1. 初始化栈
 *   2. 用 strtok 或手动扫描，把字符串按空白分成一个个 token
 *   3. 对每个 token：
 *        - 是数字（token[0] 是数字或小数点）-> 压栈
 *        - 是运算符 -> 弹两个数，算完压回
 *   4. 返回栈里剩下的那个数
 *
 * 怎么判断一个 token 是数字还是运算符？
 *   if (isdigit((unsigned char)token[0]) || token[0] == '.')
 *   数字可能是 "3" 或 "3.14" 或 "-3"
 *
 * 怎么把字符串按空格分开？
 *   最简单：用 strtok(str, " ") 循环取
 *   需要 #include <string.h>
 */

static double eval_postfix(const char *expr)
{
    /* TODO */
}


/* ============================================================
 *  【第二问】中缀转后缀（调度场法）
 * ============================================================ */

/*
 * 把中缀表达式转成后缀表达式。
 *
 * 输入："3+4*5"    输出："3 4 5 * +"
 * 输入："(3+4)*5"  输出："3 4 + 5 *"
 *
 * 算法（调度场法）：
 *   1. 准备两个栈：运算符栈、输出栈
 *   2. 从左到右扫描中缀表达式：
 *        - 遇到数字   -> 直接放进输出
 *        - 遇到 '('   -> 压运算符栈
 *        - 遇到 ')'   -> 不断弹出运算符直到遇到 '('，然后丢弃这个 '('
 *        - 遇到运算符 -> 把栈顶优先级"大于等于"它的运算符弹到输出，
 *                        然后自己压栈
 *      （等于也要弹，因为 * / 是左结合的：8/4*2 要算成 4）
 *   3. 扫完之后，把运算符栈里剩下的全部弹到输出
 *
 * 优先级怎么定？
 *   '+' '-'  -> 1
 *   '*' '/'  -> 2
 *   ')'      -> 0（特殊：遇到它就一路弹到底）
 *
 * ⚠️ 为什么"大于等于"都要弹？
 *    因为同优先级的运算要从左往右算（8/4*2 = 4，不是 1）。
 *    这个坑和递归下降版里"用循环而不是递归"是同一个道理。
 *
 * 本题要求：把结果写进 out（一个足够长的字符数组），
 *           用空格分隔，返回 out。
 */

static void infix_to_postfix(const char *infix, char *out, int out_size)
{
    /* TODO */
}


/* ============================================================
 *  工具函数（已给好，直接用）
 * ============================================================ */

/* 运算符优先级 */
static int priority(char op)
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

/* 是不是运算符 */
static int is_operator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

/* 把 src 里的内容复制到 dst（安全版 strcpy），返回拼接后长度 */
static int append_char(char *dst, int len, int size, char c)
{
    if (len + 1 >= size) {
        return len;
    }
    dst[len] = c;
    dst[len + 1] = '\0';
    return len + 1;
}


/* ============================================================
 *  主函数
 * ============================================================ */

int main(void)
{
    char input[256];
    char postfix[512];
    double value;

    printf("=== 第一问：后缀表达式求值 ===\n");
    printf("请输入后缀表达式（空格分隔，例如 3 4 5 * +）：");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 1;
    }
    {
        int i = 0;
        while (input[i] != '\0') {
            if (input[i] == '\n') { input[i] = '\0'; break; }
            i++;
        }
    }
    value = eval_postfix(input);
    printf("结果 = %g\n", value);

    printf("\n=== 第二问：中缀转后缀 ===\n");
    printf("请输入中缀表达式（例如 3+4*5）：");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 1;
    }
    {
        int i = 0;
        while (input[i] != '\0') {
            if (input[i] == '\n') { input[i] = '\0'; break; }
            i++;
        }
    }
    infix_to_postfix(input, postfix, sizeof(postfix));
    printf("后缀表达式 = %s\n", postfix);

    return 0;
}

/*
 * 伪代码（实在想不出来再看）：
 *
 * ---------------- 第一问 ----------------
 *
 * double eval_postfix(const char *expr) {
 *     NumStack st; st.top = 0;
 *     char buf[64];
 *     int i = 0;
 *
 *     while (expr[i] != '\0') {
 *         // 取出一个 token 到 buf
 *         if (expr[i] == ' ') { i++; continue; }
 *         int j = 0;
 *         while (expr[i] != '\0' && expr[i] != ' ') {
 *             buf[j++] = expr[i++];
 *         }
 *         buf[j] = '\0';
 *
 *         if (isdigit((unsigned char)buf[0]) || buf[0] == '.' || buf[0] == '-') {
 *             st.data[st.top++] = atof(buf);      // 压栈
 *         }
 *         else {
 *             double b = st.data[--st.top];       // 先弹的是右操作数
 *             double a = st.data[--st.top];       // 后弹的是左操作数
 *             double r;
 *             if (buf[0] == '+')      r = a + b;
 *             else if (buf[0] == '-') r = a - b;
 *             else if (buf[0] == '*') r = a * b;
 *             else                   r = a / b;
 *             st.data[st.top++] = r;              // 结果压回
 *         }
 *     }
 *     return st.data[0];
 * }
 *
 * ---------------- 第二问 ----------------
 *
 * void infix_to_postfix(const char *infix, char *out, int out_size) {
 *     OpStack  ops;  ops.top = 0;
 *     int olen = 0;
 *     out[0] = '\0';
 *
 *     int i = 0;
 *     while (infix[i] != '\0') {
 *         char c = infix[i];
 *
 *         if (isdigit((unsigned char)c) || c == '.') {
 *             // 读完整一个数字（含小数），加空格
 *             while (isdigit((unsigned char)infix[i]) || infix[i] == '.') {
 *                 olen = append_char(out, olen, out_size, infix[i]);
 *                 i++;
 *             }
 *             olen = append_char(out, olen, out_size, ' ');
 *         }
 *         else if (c == '(') {
 *             ops.data[ops.top++] = c;
 *             i++;
 *         }
 *         else if (c == ')') {
 *             while (ops.top > 0 && ops.data[ops.top-1] != '(') {
 *                 olen = append_char(out, olen, out_size, ops.data[--ops.top]);
 *                 olen = append_char(out, olen, out_size, ' ');
 *             }
 *             if (ops.top > 0) ops.top--;   // 丢弃 '('
 *             i++;
 *         }
 *         else if (is_operator(c)) {
 *             while (ops.top > 0 && ops.data[ops.top-1] != '(' &&
 *                    priority(ops.data[ops.top-1]) >= priority(c)) {
 *                 olen = append_char(out, olen, out_size, ops.data[--ops.top]);
 *                 olen = append_char(out, olen, out_size, ' ');
 *             }
 *             ops.data[ops.top++] = c;
 *             i++;
 *         }
 *         else {
 *             i++;   // 跳过空格等无关字符
 *         }
 *     }
 *
 *     while (ops.top > 0) {   // 剩下的运算符全部输出
 *         olen = append_char(out, olen, out_size, ops.data[--ops.top]);
 *         olen = append_char(out, olen, out_size, ' ');
 *     }
 * }
 *
 * ------------------------------------------------------------------
 * 进阶挑战：
 *   1. 把第一问和第二问串起来：输入中缀表达式，输出后缀，再输出结果
 *   2. 支持一元负号和括号内负数
 *   3. 对比一下：调度场法和递归下降，哪个代码更短？哪个更好懂？
 *      （你写过两个版本，可以对比一下）
 */

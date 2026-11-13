/*
 * 题目：计算器（设计思路问AI）
 * ============================
 * 功能：计算表达式的值
 *   输入：以字符串形式从键盘输入单个表达式，
 *         表达式由 +、-、*、/、圆括号、阿拉伯数字和小数点组成
 *   输出：计算结果
 *
 * 设计思路：递归下降解析（Recursive Descent Parsing）
 * --------------------------------------------------
 * 为什么不能直接用 a+b*c：运算符有优先级，括号还能改变优先级，
 * 所以必须把"先算谁"这件事写进程序里。递归下降的做法是——
 * 按优先级把表达式拆成三层，每层是一个函数，各层分工：
 *
 *     表达式 = 项 { ('+' | '-') 项 }      <- 最低优先级，最后算
 *     项     = 因子 { ('*' | '/') 因子 }  <- 次高优先级
 *     因子   = 数字 | '(' 表达式 ')' | 一元正负号 因子  <- 最高优先级
 *
 * 每层的 { } 表示"重复 0 次或多次"，用 while 循环实现；
 * 这样同一优先级的连续运算（如 8/4*2）自然按从左到右算，
 * 解决了左结合问题；而括号则通过"递归调用表达式层"实现。
 *
 * 三个函数的分工：
 *   parse_expression()  管加减：先拿到一个项，再看后面还有没有加减号
 *   parse_term()        管乘除：先拿到一个因子，再看后面还有没有乘除号
 *   parse_factor()      管最小单位：数字 / (表达式) / 一元正负号
 *
 * 每个函数内部都只做一件事，遇到自己管不了的东西就交下一层处理，
 * 这就是"递归下降"名字的由来。
 *
 * 错误处理：
 *   - 除数为 0        -> 提示"除数不能为 0"
 *   - 括号不匹配      -> 提示"表达式不合法"
 *   - 出现非法字符    -> 提示"多余的字符"
 *
 * 运行示例：
 *   输入: 2*3+4        输出: 10
 *   输入: (2+3)*5      输出: 25
 *   输入: 8/4*2        输出: 4        <- 注意不是 1
 *   输入: 1.5+2.5      输出: 4
 *   输入: -3*(1+2)     输出: -9
 *   输入: 10/(3-3)     输出: 错误：除数不能为 0
 */
#include <stdio.h>

#ifdef _WIN32
/* Windows 控制台默认按 GBK 解读输出，源文件是 UTF-8，中文会花屏。
   这里把控制台输出代码页切成 UTF-8，让中文正常显示。
   条件编译保证在 Linux / macOS 上也能正常编译。 */
#include <windows.h>
static void fix_console_encoding(void)
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}
#else
static void fix_console_encoding(void)
{
}
#endif

/* 全局扫描指针：p 始终指向"当前还没处理的那个字符" */
static const char *p;

/* 错误标志：0=正常，1=表达式不合法，2=除数为 0 */
static int error;

/* ---------- 工具函数 ---------- */

/* 跳过空格（允许输入 "2 * (3 + 4)" 这种带空格的表达式） */
static void skip_space(void)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
        p++;
    }
}

/* 解析一个数字，支持整数和小数，例如 12、3.14、.5 */
static double parse_number(void)
{
    double value = 0.0;
    double frac = 0.1;          /* 小数部分当前位的权值 */
    int has_digit = 0;

    /* 整数部分 */
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p - '0');
        p++;
        has_digit = 1;
    }

    /* 小数部分 */
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            value = (*p - '0') * frac + value;
            frac = frac / 10.0;
            p++;
            has_digit = 1;
        }
    }

    /* 一个数字都没有，说明这里不是合法的因子 */
    if (!has_digit) {
        error = 1;
    }
    return value;
}

/* 前置声明：因子里可能出现 '(' 表达式 ')'，要调用还没定义的表达式层 */
static double parse_expression(void);

/* 因子 = 数字 | '(' 表达式 ')' | ('+'|'-') 因子 */
static double parse_factor(void)
{
    double value;

    skip_space();

    /* 一元正负号：-3、+(2+3) */
    if (*p == '-') {
        p++;
        return -parse_factor();
    }
    if (*p == '+') {
        p++;
        return parse_factor();
    }

    /* 括号：交给表达式层算完，再吃掉右括号 */
    if (*p == '(') {
        p++;
        value = parse_expression();
        skip_space();
        if (*p != ')') {
            error = 1;          /* 少了个右括号 */
            return 0.0;
        }
        p++;
        return value;
    }

    /* 剩下的只能是数字 */
    return parse_number();
}

/* 项 = 因子 { ('*' | '/') 因子 } */
static double parse_term(void)
{
    double value = parse_factor();

    for (;;) {
        skip_space();
        if (error) {
            return 0.0;
        }

        if (*p == '*') {
            p++;
            value = value * parse_factor();
        } else if (*p == '/') {
            p++;
            double divisor = parse_factor();
            if (divisor == 0.0) {
                error = 2;      /* 除以 0 */
                return 0.0;
            }
            value = value / divisor;
        } else {
            break;             /* 遇到加减号就交回上层处理 */
        }
    }
    return value;
}

/* 表达式 = 项 { ('+' | '-') 项 } */
static double parse_expression(void)
{
    double value = parse_term();

    for (;;) {
        skip_space();
        if (error) {
            return 0.0;
        }

        if (*p == '+') {
            p++;
            value = value + parse_term();
        } else if (*p == '-') {
            p++;
            value = value - parse_term();
        } else {
            break;             /* 遇到 ')' 或字符串结尾就交回上层 */
        }
    }
    return value;
}

/* ---------- 主函数 ---------- */

int main(void)
{
    char line[1024];
    double result;

    fix_console_encoding();

    printf("请输入表达式（例如 (2+3)*5）：");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }

    p = line;
    error = 0;

    result = parse_expression();
    skip_space();

    if (error == 2) {
        printf("错误：除数不能为 0\n");
    } else if (error == 1) {
        printf("错误：表达式不合法\n");
    } else if (*p != '\0' && *p != '\n') {
        /* 表达式解析完了却还有剩余字符，说明有多余内容 */
        printf("错误：多余的字符 '%c'\n", *p);
    } else if (result >= -9.2e18 && result <= 9.2e18
               && result == (double)(long long)result) {
        /* 结果是整数就别打成 3.000000
           注意顺序：先判范围再转 long long，超范围时转换是未定义行为 */
        printf("%lld\n", (long long)result);
    } else {
        printf("%.10g\n", result);
    }

    return 0;
}

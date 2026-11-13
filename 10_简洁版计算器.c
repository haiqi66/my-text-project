/*
 * 题目：计算器
 * ============================
 * 功能：计算表达式的值
 *   输入：以字符串形式从键盘输入单个表达式，
 *         表达式由 +、-、*、/、圆括号、阿拉伯数字和小数点组成
 *   输出：计算结果
 *
 * 设计思路：递归下降解析
 * --------------------------------------------------
 * 运算符有优先级，括号还能改变优先级，所以程序必须自己判断"先算谁"。
 * 做法是按优先级把表达式拆成三层，每层一个函数，各管一段：
 *
 *     表达式 = 项 { ('+' | '-') 项 }      <- 最低优先级
 *     项     = 因子 { ('*' | '/') 因子 }  <- 次高优先级
 *     因子   = 数字 | '(' 表达式 ')' | 一元负号 因子  <- 最高优先级
 *
 * 每层的 { } 表示"重复 0 次或多次"，用 for 循环实现，
 * 于是同优先级的连续运算（8/4*2）自然从左往右算，解决了左结合问题；
 * 括号则通过"因子层回调表达式层"实现递归。
 *
 * 三个函数的分工：
 *   parse_expression()  管加减
 *   parse_term()        管乘除
 *   parse_factor()      管最小单位：数字 / 括号 / 一元负号
 *
 * 编译运行：
 *   gcc -Wall -Wextra -std=c99 calc.c -o calc.exe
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
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* 全局扫描指针 p：始终指向"当前还没处理的那个字符" */
static const char *p;

/* 错误标志：0=正常，1=表达式不合法，2=除数为 0 */
static int error;

/* ---------- 工具函数 ---------- */

/* 跳过空白，让 "2 * (3 + 4)" 这种带空格的输入也能算 */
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
    double frac  = 0.1;          /* 小数部分当前位的权值 */
    int    has_digit = 0;

    /* 整数部分 */
    while (isdigit((unsigned char)*p)) {
        value = value * 10 + (*p - '0');
        p++;
        has_digit = 1;
    }

    /* 小数部分 */
    if (*p == '.') {
        p++;
        while (isdigit((unsigned char)*p)) {
            value += (*p - '0') * frac;
            frac /= 10.0;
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

/* 前置声明：因子里会出现 '(' 表达式 ')'，要调用还没定义的表达式层 */
static double parse_expression(void);

/* 因子 = 数字 | '(' 表达式 ')' | '-' 因子 */
static double parse_factor(void)
{
    double value;

    skip_space();

    /* 一元负号：-3、-(1+2) */
    if (*p == '-') {
        p++;
        return -parse_factor();
    }

    /* 括号：交给表达式层算完，再吃掉右括号 */
    if (*p == '(') {
        p++;
        value = parse_expression();
        skip_space();
        if (*p != ')') {
            error = 1;          /* 少了右括号 */
            return 0.0;
        }
        p++;
        return value;
    }

    /* 剩下的只能是数字 */
    if (!isdigit((unsigned char)*p) && *p != '.') {
        error = 1;
        return 0.0;
    }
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
            double divisor;
            p++;
            divisor = parse_factor();
            if (error) {
                return 0.0;
            }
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
    char   expr[256];
    double result;

#ifdef _WIN32
    /* 控制台默认按 GBK 解读输出，源文件是 UTF-8，中文提示会花屏 */
    SetConsoleOutputCP(65001);
#endif

    printf("请输入表达式（例如 (2+3)*5）：");
    if (fgets(expr, sizeof(expr), stdin) == NULL) {
        return 1;
    }

    p = expr;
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
    } else {
        /* %.10g 会自动去掉末尾多余的 0：10 而不是 10.0000000000 */
        printf("%.10g\n", result);
    }

    return 0;
}

/*
 * 练习 11：计算器（递归下降解析）⭐⭐⭐⭐
 * ============================
 * 输入一个表达式（由 + - * / 、圆括号、阿拉伯数字和小数点组成），
 * 输出它的值。
 *
 * 这题真正要考的东西不是四则运算，而是"带括号的表达式求值"——
 * 程序必须自己判断"谁先算"。做法是把运算符优先级翻译成函数层次：
 *
 *     表达式 = 项 { ('+' | '-') 项 }      <- 最低优先级
 *     项     = 因子 { ('*' | '/') 因子 }  <- 次高优先级
 *     因子   = 数字 | '(' 表达式 ')' | 一元负号 因子  <- 最高优先级
 *
 * 每层的 { } 表示"重复 0 次或多次"，用 for 循环实现。
 * 括号靠"因子层回调表达式层"实现递归。
 *
 * 全局约定（所有层共用）：
 *   p      —— 扫描指针，始终指向"当前还没处理的字符"
 *   error  —— 错误标志，0正常 / 1语法错 2除零
 *   进门   —— p 指向我要处理的东西
 *   出门   —— 该吃的字符吃掉，p 指向下一个待处理的东西
 *              返回值 = 算好的结果
 *
 * 写代码的顺序（别跳步）：
 *   1. parse_number   —— 最独立，先写它
 *   2. parse_factor   —— 最关键的一层，处理数字/括号/负号
 *   3. parse_term     —— 套模板，管乘除
 *   4. parse_expression—— 套模板，管加减
 *   5. main           —— 接上，判断错误
 *
 * 编译运行：
 *   gcc -Wall -Wextra -std=c99 11_计算器_自己写.c -o 11.exe
 *
 * 自查用例（每写完一层测一次）：
 *   2*3+4      -> 10     基本优先级
 *   (2+3)*5    -> 25     括号
 *   8/4*2      -> 4      左结合！写成 1 就是循环写反了
 *   1.5+2.5    -> 4      小数
 *   -3*(1+2)   -> -9     一元负号
 *   10/(3-3)   -> 报错：除数不能为 0
 */
#include <stdio.h>
#include <ctype.h>

/* ---------- 全局状态 ---------- */
/*
 * 为什么用全局变量？
 * 因为三层函数（表达式层/项层/因子层）要共享同一份"读到哪了"的状态。
 * 如果改成参数传，签名会变成 double parse_term(const char **p, int *error)，
 * 很难看，而且每层都要多传两个参数。
 * 全局变量让"共享状态"这件事变得自然。
 */

static const char *p;   /* 扫描指针 */
static int error;       /* 0=正常 1=语法错 2=除零 */

/* ---------- 工具：跳过空白 ---------- */
/* 让 "2 * (3 + 4)" 这种带空格的输入也能算 */

static void skip_space(void)
{
    while (isspace((unsigned char)*p)) {
        p++;
    }
}


/* ---------- 第 1 层：读一个数字 ---------- */
/*
 * 把 p 开头的一段数字读出来，返回它的值。
 * 要支持：12、3.14、.5
 *
 * 整数部分用 value = value * 10 + (*p - '0') 累加。
 * 小数部分的权值 frac 从 0.1 开始，每读一位就除以 10。
 *
 * ⚠️ 字符比较的坑（这次就是栽在这）：
 *    要判断"当前字符是不是数字"，必须拿字符和字符比：
 *        *p >= '0' && *p <= '9'      ✅ 正确
 *    不能拿字符和数字比：
 *        *p >= 0 && *p <= 9          ❌ 错
 *    原因：*p 是 char（ASCII 码），'5' 的码是 53，不是 5。
 *         '5' >= 0 恒成立，'5' <= 9 恒不成立（53 > 9）。
 *         所以那样写的话，小数部分一个字符都读不到。
 */

static double parse_number(void)
{
    double value = 0.0;
    double frac  = 0.1;
    int    has_digit = 0;

    /* 整数部分 */
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p - '0');   /* '5' - '0' = 5 */
        p++;
        has_digit = 1;
    }

    /* 小数部分 */
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {   /* ← 必须是字符比较 */
            value = value + (*p - '0') * frac;
            frac = frac / 10;
            p++;
            has_digit = 1;
        }
    }

    /* 一个数字都没读到 */
    if (has_digit == 0) {
        error = 1;
    }

    return value;
}


/* ---------- 前置声明 ---------- */
/*
 * parse_factor 里遇到 '(' 要调用 parse_expression，
 * 但它定义在后面，所以必须先声明。
 *
 * 为什么需要？因为 C 编译器是从上往下读代码的。
 * 三层函数互相调用会绕成一个圈：
 *     parse_expression -> parse_term -> parse_factor -> parse_expression
 * 总有一个得"先用后定义"，所以要提前"预告"一声。
 *
 * 类比：作文里第一次提到"小明"，先写"（前文提到的）小明"，后面再正式介绍。
 */

static double parse_expression(void);


/* ---------- 第 2 层：因子（最关键） ---------- */
/*
 * 因子 = 数字 | '(' 表达式 ')' | 一元负号 因子
 *
 * 三种情况用 if - else if - else 分支处理，顺序很重要：
 *   看到 '('  -> 吃掉它，调 parse_expression() 算内部，
 *                再检查并吃掉 ')'，返回算好的值
 *   看到 '-'  -> 吃掉它，递归调用 parse_factor() 再取负
 *   其它      -> 交给 parse_number()
 *
 * 为什么负号要递归调自己？因为 -3、--3、-(1+2) 都合法。
 *
 * 括号那一支还要检查：如果算完内部后 p 指向的不是 ')'，
 * 说明用户少打了右括号，要设 error = 1。
 */

static double parse_factor(void)
{
    double value;

    skip_space();

    if (*p == '(') {
        p++;                            /* 吃掉左括号 */
        value = parse_expression();    /* 递归算括号内部 */
        skip_space();
        if (*p != ')') {
            error = 1;                 /* 少右括号 */
            return 0.0;
        }
        p++;                            /* 吃掉右括号 */
        return value;
    }
    else if (*p == '-') {
        p++;                            /* 吃掉负号 */
        return -parse_factor();        /* 递归，取负 */
    }
    else {
        /* 既不是括号也不是负号，那就应该是数字。
           如果连数字都不是，parse_number 会设 error = 1。 */
        return parse_number();
    }
}


/* ---------- 第 3 层：项（管乘除） ---------- */
/*
 * 项 = 因子 { ('*' | '/') 因子 }
 *
 * 套模板：先要一个因子，然后循环吃乘除号。
 * 这个循环同时保证了"左结合"：8/4*2 必须算成 4 而不是 1。
 *
 * 除法要先取出除数、判断是不是 0，再做除法。
 * 除数为 0 时设 error = 2。
 *
 * 循环开头要检查 error：下层已经出错了就别继续算，
 * 否则 parse_number 会在字符串末尾死循环。
 */

static double parse_term(void)
{
    double value = parse_factor();

    for (;;) {
        skip_space();
        if (error) return 0.0;

        if (*p == '*') {
            p++;
            value = value * parse_factor();
        } else if (*p == '/') {
            p++;
            double divisor = parse_factor();
            if (error) return 0.0;
            if (divisor == 0.0) { error = 2; return 0.0; }
            value = value / divisor;
        } else {
            break;      /* 不是乘除号，交给上层处理 */
        }
    }
    return value;
}


/* ---------- 第 4 层：表达式（管加减） ---------- */
/*
 * 表达式 = 项 { ('+' | '-') 项 }
 *
 * 和 parse_term 几乎一模一样：
 *   下层单位从 parse_factor 换成 parse_term
 *   运算符从 * / 换成 + -
 *
 * 最后写这一层时你会发现：优先级链闭合了，程序突然就能对了。
 */

static double parse_expression(void)
{
    double value = parse_term();

    for (;;) {
        skip_space();
        if (error) return 0.0;

        if (*p == '+') {
            p++;
            value = value + parse_term();
        } else if (*p == '-') {
            p++;
            value = value - parse_term();
        } else {
            break;
        }
    }
    return value;
}


/* ---------- 主函数 ---------- */

int main(void)
{
    char   expr[256];
    double result;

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
        printf("错误：多余的字符 '%c'\n", *p);
    } else {
        /* %.10g 会自动去掉末尾多余的 0：10 而不是 10.0000000000 */
        printf("%.10g\n", result);
    }

    return 0;
}

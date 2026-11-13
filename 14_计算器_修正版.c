/*
 * 用户自己重写的版本 —— 修正 4 个 bug 后
 *   Bug1: main 里漏了 result = parse_expression();   （致命，表达式根本没被解析）
 *   Bug2: parse_expression 里 if(+)/if(-) 缺 else，应为 if/else if
 *   Bug3: parse_factor 里 skip_space; 漏括号，取了函数地址但没调用
 *   Bug4: 错误提示编号反了（error==1 是语法错，error==2 才是除零）
 *
 * 编译：
 *   gcc -Wall -Wextra -std=c99 calc.c -o calc.exe
 */
#include<stdio.h>
#include<ctype.h>

/* 全局扫描指针 */
static const char *p;
/* 错误标志：0=正常 1=语法错 2=除零 */
static int error;

/* 跳过空白，让 "2 * (3 + 4)" 也能算 */
static void skip_space(void){
    while(isspace((unsigned char)*p)){
        p++;
    }
}

/* 读一个数字：12、3.14、.5 */
static double parse_number(void){
    double value = 0.0;
    double frac = 0.1;
    int has_digit = 0;

    while(*p>='0' && *p<='9'){
        value = value*10+(*p-'0');
        p++;
        has_digit = 1;
    }
    if(*p == '.'){
        p++;
        while(*p>='0' && *p<='9'){
            value = value + (*p-'0')*frac;
            frac = frac/10;
            p++;
            has_digit = 1;
        }
    }
    if(has_digit == 0){
        error = 1;
    }
    return value;
}

/* 前置声明：parse_factor 要调用它 */
static double parse_expression(void);

/* 因子 = 数字 | '(' 表达式 ')' | 一元负号 因子 */
static double parse_factor(void){
    double value;

    skip_space();               /* ← 原来漏了括号 */

    if (*p == '('){
        p++;
        value = parse_expression();
        skip_space();
        if(*p != ')'){
            error = 1;
            return 0.0;
        }
        p++;
        return value;
    }
    else if (*p == '-'){
        p++;
        return -parse_factor();
    }
    else {
        return parse_number();
    }
}

/* 项 = 因子 { ('*' | '/') 因子 } */
static double parse_term(void){
    double value = parse_factor();

    for(;;){
        skip_space();
        if(error){
            return 0.0;
        }
        if(*p == '*'){
            p++;
            value = value*parse_factor();
        }
        else if(*p == '/'){
            p++;
            double divisor = parse_factor();
            if(error){
                return 0.0;
            }
            if(divisor == 0.0){
                error =2;
                return 0.0;
            }
            value = value / divisor;
        }
        else{
            break;
        }
    }
    return value;
}

/* 表达式 = 项 { ('+' | '-') 项 } */
static double parse_expression(void){
    double value = parse_term();

    for(;;){
        skip_space();
        if(error){
            return 0.0;
        }
        if(*p=='+'){
            p++;
            value = value + parse_term();
        }
        else if(*p == '-'){      /* ← 原来是独立的 if，必须改成 else if */
            p++;
            value = value - parse_term();
        }
        else{
            break;
        }
    }
    return value;
}

int main(void){
    char expr[256];
    double result;

    printf("请输入你想计算的表达式：");
    if(fgets(expr,sizeof(expr),stdin)==NULL){
        return 1;
    }

    p = expr;
    error = 0;

    result = parse_expression();   /* ← 缺的就是这一行！ */
    skip_space();

    if(error == 2){
        printf("除数不能为零。\n");
    }
    else if(error == 1){
        printf("表达式输入错误。\n");
    }
    else if(*p != '\0' && *p != '\n'){
        printf("表达式中含有多余字符。\n");
    }
    else{
        printf("%.10g\n",result);
    }

    return 0;
}

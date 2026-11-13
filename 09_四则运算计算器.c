/*
 * ============================================================================
 *  四则运算计算器  v2.0
 * ----------------------------------------------------------------------------
 *  功能总览
 *    1. 交互式 REPL：连续输入表达式，命令随时控制程序行为
 *    2. 双求值引擎（互相独立实现，可交叉验证）：
 *         · RD  递归下降解析（Recursive Descent）—— 按优先级分层的语法分析
 *         · RPN 调度场法 / 逆波兰（Shunting-yard）—— 运算符栈转后缀再求值
 *       verify 模式下两者同时计算并比对结果，能互相抓 bug
 *    3. 变量：SET 命令定义，表达式中直接引用
 *    4. 数学函数：sqrt sin cos tan ln log exp abs floor ceil round
 *       及反函数 asin acos atan sinh cosh tanh
 *    5. 完整错误处理：除零、括号不匹配、非法字符、未定义变量、定义域越界，
 *       且能精确指出错误发生在第几个字符
 *    6. 历史记录 / 统计信息 / 性能基准测试 / 演示模式
 *
 *  表达式语法（EBNF）
 *    expression := term { ('+' | '-') term }
 *    term       := power { ('*' | '/' | '%') power }
 *    power      := unary [ '^' power ]                -- 右结合
 *    unary      := ('+' | '-') unary | primary
 *    primary    := number | identifier | identifier '(' args ')' | '(' expression ')'
 *    number     := digits [ '.' digits ]
 *
 *  编译
 *    gcc -Wall -Wextra -std=c99 09_四则运算计算器.c -o 09.exe -lm
 *
 *  作者：小氦   |   练习编号 09
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdarg.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* ------------------------------------------------------------------ 常量 */

#define MAX_LINE       1024
#define MAX_TOKENS     512
#define MAX_VARS       64
#define MAX_HISTORY    100
#define MAX_FUNC_ARGS  8
#define NAME_LEN       32
#define VALUE_LEN      64

/* ------------------------------------------------------------ 控制台外观 */

#define CLR_RED   "\033[31m"
#define CLR_GREEN "\033[32m"
#define CLR_YELL  "\033[33m"
#define CLR_BLUE  "\033[34m"
#define CLR_CYAN  "\033[36m"
#define CLR_GREY  "\033[90m"
#define CLR_BOLD  "\033[1m"
#define CLR_RESET "\033[0m"

static int g_color = 1;

static void console_init(void)
{
#ifdef _WIN32
    /* Windows 控制台默认按 GBK 解读输出，而源文件是 UTF-8，中文会花屏 */
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    {
        /* 打开 VT 转义支持，ANSI 颜色才能生效 */
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode)) {
            SetConsoleMode(h, mode | 0x0004 /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */);
        }
    }
#endif
    setvbuf(stdout, NULL, _IONBF, 0);
}

/* 颜色包装：关掉颜色时原样返回 */
static const char *C(const char *code)
{
    return g_color ? code : "";
}

/* ------------------------------------------------------------ 错误定义 */

enum {
    ERR_NONE = 0,
    ERR_SYNTAX,     /* 语法错误 / 括号不匹配 / 非法字符 */
    ERR_DIVZERO,    /* 除零或模零 */
    ERR_UNDEF_VAR,  /* 变量未定义 */
    ERR_BAD_FUNC,   /* 未知函数 */
    ERR_ARG_COUNT,  /* 函数参数个数不对 */
    ERR_DOMAIN,     /* 定义域错误，例如 sqrt(-1) */
    ERR_LIMIT       /* 超出规模限制 */
};

static const char *err_headline(int code)
{
    switch (code) {
    case ERR_SYNTAX:    return "语法错误";
    case ERR_DIVZERO:   return "除数不能为 0";
    case ERR_UNDEF_VAR: return "变量未定义";
    case ERR_BAD_FUNC:  return "未知函数";
    case ERR_ARG_COUNT: return "参数个数不对";
    case ERR_DOMAIN:    return "参数超出定义域";
    case ERR_LIMIT:     return "超出规模限制";
    default:            return "未知错误";
    }
}

/* --------------------------------------------------------- 词法：Token */

typedef enum {
    TK_END = 0,   /* 结束 */
    TK_NUM,       /* 数字 */
    TK_IDENT,     /* 标识符（变量名或函数名） */
    TK_OP,        /* 运算符 */
    TK_LPAREN,
    TK_RPAREN,
    TK_COMMA
} TokType;

typedef struct {
    TokType type;
    double num;              /* TK_NUM 的值 */
    char    text[NAME_LEN];  /* TK_IDENT 的名字 / TK_OP 的符号 */
    int     pos;             /* 在原字符串中的起始下标，用于错误定位 */
} Token;

/* --------------------------------------------------------- 数学函数表 */

typedef double (*Fn1)(double);

typedef struct {
    const char *name;
    Fn1         fn;
    const char *desc;
} FuncEntry;

static const FuncEntry g_funcs[] = {
    { "sqrt",  sqrt,  "平方根" },
    { "abs",   fabs,  "绝对值" },
    { "sin",   sin,   "正弦（弧度）" },
    { "cos",   cos,   "余弦（弧度）" },
    { "tan",   tan,   "正切（弧度）" },
    { "asin",  asin,  "反正弦" },
    { "acos",  acos,  "反余弦" },
    { "atan",  atan,  "反正切" },
    { "sinh",  sinh,  "双曲正弦" },
    { "cosh",  cosh,  "双曲余弦" },
    { "tanh",  tanh,  "双曲正切" },
    { "ln",    log,   "自然对数 ln" },
    { "log",   log10, "常用对数 lg" },
    { "exp",   exp,   "自然指数 e^x" },
    { "floor", floor, "向下取整" },
    { "ceil",  ceil,  "向上取整" },
    { "round", round, "四舍五入" }
};

#define FUNC_COUNT ((int)(sizeof(g_funcs) / sizeof(g_funcs[0])))

static const FuncEntry *func_find(const char *name)
{
    int i;
    for (i = 0; i < FUNC_COUNT; i++) {
        if (strcmp(g_funcs[i].name, name) == 0) {
            return &g_funcs[i];
        }
    }
    return NULL;
}

/* ------------------------------------------------------------ 变量表 */

typedef struct {
    char   name[NAME_LEN];
    double value;
} Var;

static Var   g_vars[MAX_VARS];
static int   g_var_count;

static const Var *var_find(const char *name)
{
    int i;
    for (i = 0; i < g_var_count; i++) {
        if (strcmp(g_vars[i].name, name) == 0) {
            return &g_vars[i];
        }
    }
    return NULL;
}

/* 设置变量；同名则覆盖，返回 0 成功 / -1 变量表已满 */
static int var_set(const char *name, double value)
{
    int i;
    for (i = 0; i < g_var_count; i++) {
        if (strcmp(g_vars[i].name, name) == 0) {
            g_vars[i].value = value;
            return 0;
        }
    }
    if (g_var_count >= MAX_VARS) {
        return -1;
    }
    snprintf(g_vars[g_var_count].name, NAME_LEN, "%s", name);
    g_vars[g_var_count].value = value;
    g_var_count++;
    return 0;
}

static void var_clear(void)
{
    g_var_count = 0;
}

/* ------------------------------------------------------ 错误上下文 */

typedef struct {
    int  code;                /* 错误码，0 表示没错 */
    int  pos;                 /* 出错字符在原字符串中的下标 */
    char detail[96];          /* 补充说明 */
} ErrInfo;

static void err_set(ErrInfo *e, int code, int pos, const char *fmt, ...)
{
    va_list ap;
    if (e->code != ERR_NONE) {
        return;                 /* 只保留第一个错误 */
    }
    e->code = code;
    e->pos  = pos;
    va_start(ap, fmt);
    vsnprintf(e->detail, sizeof(e->detail), fmt, ap);
    va_end(ap);
}

/* ------------------------------------------------------------ 词法分析 */

/*
 * 把一行字符串切成 Token 序列。
 * 识别：数字、标识符、运算符、括号、逗号。
 */
static int tokenize(const char *src, Token *toks, int max_toks, ErrInfo *err)
{
    int n = 0;
    int i = 0;

    while (src[i] != '\0') {
        if (isspace((unsigned char)src[i])) {
            i++;
            continue;
        }

        if (n >= max_toks) {
            err_set(err, ERR_LIMIT, i, "表达式过长（token 超过 %d 个）", max_toks);
            return -1;
        }

        /* --- 数字 --- */
        if (isdigit((unsigned char)src[i]) || src[i] == '.') {
            double value = 0.0;
            double frac  = 0.1;
            int    digits = 0;
            int    start  = i;

            while (isdigit((unsigned char)src[i])) {
                value = value * 10.0 + (src[i] - '0');
                i++;
                digits++;
            }
            if (src[i] == '.') {
                i++;
                while (isdigit((unsigned char)src[i])) {
                    value += (src[i] - '0') * frac;
                    frac /= 10.0;
                    i++;
                    digits++;
                }
            }
            if (digits == 0) {
                err_set(err, ERR_SYNTAX, start, "这里应该是一个数字");
                return -1;
            }
            toks[n].type = TK_NUM;
            toks[n].num  = value;
            toks[n].pos  = start;
            n++;
            continue;
        }

        /* --- 标识符 --- */
        if (isalpha((unsigned char)src[i]) || src[i] == '_') {
            int start = i;
            int len   = 0;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') {
                if (len < NAME_LEN - 1) {
                    toks[n].text[len++] = src[i];
                }
                i++;
            }
            toks[n].text[len] = '\0';
            toks[n].type = TK_IDENT;
            toks[n].pos  = start;
            n++;
            continue;
        }

        /* --- 运算符与括号 --- */
        toks[n].pos = i;
        switch (src[i]) {
        case '+': case '-': case '*': case '/': case '%': case '^':
            toks[n].type = TK_OP;
            toks[n].text[0] = src[i];
            toks[n].text[1] = '\0';
            break;
        case '(':
            toks[n].type = TK_LPAREN;
            break;
        case ')':
            toks[n].type = TK_RPAREN;
            break;
        case ',':
            toks[n].type = TK_COMMA;
            break;
        default:
            err_set(err, ERR_SYNTAX, i, "非法字符 '%c'", src[i]);
            return -1;
        }
        i++;
        n++;
    }

    toks[n].type = TK_END;
    toks[n].pos  = i;
    return n;
}

/* ============================================================
 *  引擎一：递归下降解析（Recursive Descent）
 * ============================================================ */

typedef struct {
    const Token *toks;
    int         ntok;
    int         pos;         /* 当前消费到第几个 token */
    ErrInfo    *err;
} RDParser;

/* 前置声明：各层互相递归 */
static double rd_expression(RDParser *rd);

static double rd_primary(RDParser *rd)
{
    const Token *t = &rd->toks[rd->pos];

    if (t->type == TK_NUM) {
        rd->pos++;
        return t->num;
    }

    if (t->type == TK_LPAREN) {
        double v;
        rd->pos++;
        v = rd_expression(rd);
        if (rd->err->code != ERR_NONE) {
            return 0.0;
        }
        if (rd->toks[rd->pos].type != TK_RPAREN) {
            err_set(rd->err, ERR_SYNTAX, rd->toks[rd->pos].pos,
                    "缺少右括号 ')'");
            return 0.0;
        }
        rd->pos++;
        return v;
    }

    if (t->type == TK_IDENT) {
        char name[NAME_LEN];
        const FuncEntry *fn;
        const Var *var;

        strcpy(name, t->text);

        /* 后面紧跟 '(' => 函数调用 */
        if (rd->toks[rd->pos + 1].type == TK_LPAREN) {
            double arg = 0.0;
            double result;

            fn = func_find(name);
            if (fn == NULL) {
                err_set(rd->err, ERR_BAD_FUNC, t->pos, "没有叫 '%s' 的函数", name);
                return 0.0;
            }
            rd->pos += 2;                       /* 跳过函数名和 '(' */
            arg = rd_expression(rd);
            if (rd->err->code != ERR_NONE) {
                return 0.0;
            }
            if (rd->toks[rd->pos].type != TK_RPAREN) {
                err_set(rd->err, ERR_SYNTAX, rd->toks[rd->pos].pos,
                        "函数 '%s' 缺少右括号 ')'", name);
                return 0.0;
            }
            rd->pos++;

            result = fn->fn(arg);
            if (isnan(result)) {
                err_set(rd->err, ERR_DOMAIN, t->pos,
                        "%s 的参数超出定义域", name);
                return 0.0;
            }
            return result;
        }

        /* 否则当作变量 */
        var = var_find(name);
        if (var == NULL) {
            err_set(rd->err, ERR_UNDEF_VAR, t->pos,
                    "变量 '%s' 没有定义（可用 SET 命令定义）", name);
            return 0.0;
        }
        rd->pos++;
        return var->value;
    }

    if (t->type == TK_END) {
        err_set(rd->err, ERR_SYNTAX, t->pos, "表达式意外结束了");
    } else {
        err_set(rd->err, ERR_SYNTAX, t->pos, "这里缺少一个操作数");
    }
    return 0.0;
}

/* unary := ('+' | '-') unary | primary */
static double rd_unary(RDParser *rd)
{
    const Token *t = &rd->toks[rd->pos];

    if (t->type == TK_OP && t->text[0] == '-') {
        rd->pos++;
        return -rd_unary(rd);
    }
    if (t->type == TK_OP && t->text[0] == '+') {
        rd->pos++;
        return rd_unary(rd);
    }
    return rd_primary(rd);
}

/* power := unary [ '^' power ]   —— 右结合：2^3^2 = 2^(3^2) */
static double rd_power(RDParser *rd)
{
    double base = rd_unary(rd);

    if (rd->err->code != ERR_NONE) {
        return 0.0;
    }
    if (rd->toks[rd->pos].type == TK_OP && rd->toks[rd->pos].text[0] == '^') {
        double exp;
        rd->pos++;
        exp = rd_power(rd);                   /* 递归 => 右结合 */
        if (rd->err->code != ERR_NONE) {
            return 0.0;
        }
        return pow(base, exp);
    }
    return base;
}

/* term := power { ('*' | '/' | '%') power } */
static double rd_term(RDParser *rd)
{
    double value = rd_power(rd);

    for (;;) {
        const Token *t;
        if (rd->err->code != ERR_NONE) {
            return 0.0;
        }
        t = &rd->toks[rd->pos];
        if (t->type != TK_OP) {
            break;
        }
        if (t->text[0] == '*') {
            rd->pos++;
            value *= rd_power(rd);
        } else if (t->text[0] == '/') {
            double divisor;
            rd->pos++;
            divisor = rd_power(rd);
            if (rd->err->code != ERR_NONE) {
                return 0.0;
            }
            if (divisor == 0.0) {
                err_set(rd->err, ERR_DIVZERO, t->pos, "这里除以了 0");
                return 0.0;
            }
            value /= divisor;
        } else if (t->text[0] == '%') {
            double divisor;
            rd->pos++;
            divisor = rd_power(rd);
            if (rd->err->code != ERR_NONE) {
                return 0.0;
            }
            if (divisor == 0.0) {
                err_set(rd->err, ERR_DIVZERO, t->pos, "这里对 0 取模");
                return 0.0;
            }
            value = fmod(value, divisor);
        } else {
            break;
        }
    }
    return value;
}

/* expression := term { ('+' | '-') term } */
static double rd_expression(RDParser *rd)
{
    double value = rd_term(rd);

    for (;;) {
        const Token *t;
        if (rd->err->code != ERR_NONE) {
            return 0.0;
        }
        t = &rd->toks[rd->pos];
        if (t->type != TK_OP) {
            break;
        }
        if (t->text[0] == '+') {
            rd->pos++;
            value += rd_term(rd);
        } else if (t->text[0] == '-') {
            rd->pos++;
            value -= rd_term(rd);
        } else {
            break;
        }
    }
    return value;
}

/* 引擎一入口 */
static double eval_rd(const Token *toks, int ntok, ErrInfo *err)
{
    RDParser rd;
    double v;

    rd.toks = toks;
    rd.ntok = ntok;
    rd.pos  = 0;
    rd.err  = err;

    v = rd_expression(&rd);
    if (err->code != ERR_NONE) {
        return 0.0;
    }
    if (toks[rd.pos].type != TK_END) {
        err_set(err, ERR_SYNTAX, toks[rd.pos].pos, "这里多了一段没用的内容");
        return 0.0;
    }
    return v;
}

/* ============================================================
 *  引擎二：调度场法 / 逆波兰（Shunting-yard）
 * ============================================================ */

static int op_priority(char op)
{
    switch (op) {
    case '+': case '-': return 1;
    case '*': case '/': case '%': return 2;
    case '^': return 3;
    default: return 0;
    }
}

static int op_is_right_assoc(char op)
{
    return op == '^';
}

#define RPN_STACK_MAX  MAX_TOKENS

typedef struct {
    double stack[MAX_TOKENS];
    int    top;
} NumStack;

static void ns_push(NumStack *s, double v)
{
    if (s->top < MAX_TOKENS) {
        s->stack[s->top++] = v;
    }
}

static double ns_pop(NumStack *s)
{
    if (s->top > 0) {
        return s->stack[--s->top];
    }
    return 0.0;
}

/* 运算符栈的元素：二元运算符 / 一元运算符 / 待调用的函数 / 左括号 */
typedef struct {
    char            op;      /* '+','-','*','/','%','^','(' ；函数项为 0 */
    int             unary;   /* 1 = 一元（前缀）运算符 */
    const FuncEntry *fn;     /* 函数项非空 */
} OpItem;

static void op_push(OpItem *st, int *top, OpItem item)
{
    if (*top < RPN_STACK_MAX) {
        st[(*top)++] = item;
    }
}

/* 栈中元素的优先级：一元运算符最高，其次是乘方，再是乘除，最后是加减 */
static int op_item_priority(const OpItem *it)
{
    if (it->fn != NULL) {
        return 0;
    }
    if (it->unary) {
        return 4;
    }
    return op_priority(it->op);
}

/* 弹出一个运算符并对数字栈顶做运算 */
static int rpn_apply(OpItem item, NumStack *num, int pos, ErrInfo *err)
{
    double b, a;

    if (item.fn != NULL) {
        /* 一元函数：取一个参数 */
        double arg = ns_pop(num);
        double r   = item.fn->fn(arg);
        if (isnan(r)) {
            err_set(err, ERR_DOMAIN, pos, "%s 的参数超出定义域", item.fn->name);
            return -1;
        }
        ns_push(num, r);
        return 0;
    }

    if (item.unary) {
        /* 一元运算符：只取一个操作数 */
        double arg = ns_pop(num);
        if (item.op == '-') {
            arg = -arg;
        }
        ns_push(num, arg);
        return 0;
    }

    b = ns_pop(num);
    a = ns_pop(num);
    switch (item.op) {
    case '+': ns_push(num, a + b); break;
    case '-': ns_push(num, a - b); break;
    case '*': ns_push(num, a * b); break;
    case '/':
        if (b == 0.0) {
            err_set(err, ERR_DIVZERO, pos, "这里除以了 0");
            return -1;
        }
        ns_push(num, a / b);
        break;
    case '%':
        if (b == 0.0) {
            err_set(err, ERR_DIVZERO, pos, "这里对 0 取模");
            return -1;
        }
        ns_push(num, fmod(a, b));
        break;
    case '^': ns_push(num, pow(a, b)); break;
    default:
        err_set(err, ERR_SYNTAX, pos, "内部错误：非法运算符");
        return -1;
    }
    return 0;
}

/*
 * 判断一个 +/- 是前缀（一元）还是中缀（二元）。
 * 规则：出现在表达式开头、运算符之后、左括号之后的都是前缀。
 */
static int is_prefix_minus(const Token *toks, int i)
{
    if (i == 0) {
        return 1;
    }
    switch (toks[i - 1].type) {
    case TK_OP:
    case TK_LPAREN:
    case TK_COMMA:
        return 1;
    default:
        return 0;
    }
}

/*
 * 引擎二入口：中缀转后缀（调度场法），再用数字栈求值。
 */
static double eval_rpn(const Token *toks, int ntok, ErrInfo *err)
{
    OpItem   opstack[RPN_STACK_MAX];
    int      op_top = 0;
    NumStack num;
    int      i;

    num.top = 0;

    for (i = 0; i < ntok && toks[i].type != TK_END; i++) {
        const Token *t = &toks[i];

        if (t->type == TK_NUM) {
            ns_push(&num, t->num);
        } else if (t->type == TK_IDENT) {
            /* 后面紧跟 '(' => 函数调用，否则当作变量 */
            if (toks[i + 1].type == TK_LPAREN) {
                OpItem item;
                const FuncEntry *fn = func_find(t->text);
                if (fn == NULL) {
                    err_set(err, ERR_BAD_FUNC, t->pos, "没有叫 '%s' 的函数", t->text);
                    return 0.0;
                }
                item.op    = 0;
                item.unary = 0;
                item.fn    = fn;
                op_push(opstack, &op_top, item);
            } else {
                const Var *var = var_find(t->text);
                if (var == NULL) {
                    err_set(err, ERR_UNDEF_VAR, t->pos,
                            "变量 '%s' 没有定义", t->text);
                    return 0.0;
                }
                ns_push(&num, var->value);
            }
        } else if (t->type == TK_LPAREN) {
            OpItem item;
            item.op    = '(';
            item.unary = 0;
            item.fn    = NULL;
            op_push(opstack, &op_top, item);
        } else if (t->type == TK_RPAREN) {
            /* 先把本层括号里的运算符算完 */
            while (op_top > 0 && opstack[op_top - 1].op != '(') {
                OpItem item = opstack[--op_top];
                if (rpn_apply(item, &num, t->pos, err) != 0) {
                    return 0.0;
                }
            }
            if (op_top == 0) {
                err_set(err, ERR_SYNTAX, t->pos, "括号不匹配，多了 ')'");
                return 0.0;
            }
            op_top--;                        /* 弹出 '(' */
            /* 如果 '(' 之上压着函数，说明这是个函数调用，现在执行它 */
            if (op_top > 0 && opstack[op_top - 1].fn != NULL) {
                OpItem fitem = opstack[--op_top];
                if (rpn_apply(fitem, &num, t->pos, err) != 0) {
                    return 0.0;
                }
            }
        } else if (t->type == TK_OP) {
            char op = t->text[0];
            int  prefix = ((op == '-' || op == '+') && is_prefix_minus(toks, i));

            /* 前缀运算符：优先级最高，右结合，直接压栈不弹栈 */
            if (prefix) {
                OpItem item;
                item.op    = op;
                item.unary = 1;
                item.fn    = NULL;
                op_push(opstack, &op_top, item);
                continue;
            }

            while (op_top > 0 && opstack[op_top - 1].op != '(') {
                int top_pri = op_item_priority(&opstack[op_top - 1]);
                int my_pri  = op_priority(op);
                int higher  = top_pri > my_pri;
                int equal   = top_pri == my_pri;
                if (higher || (equal && !op_is_right_assoc(op))) {
                    OpItem item = opstack[--op_top];
                    if (rpn_apply(item, &num, t->pos, err) != 0) {
                        return 0.0;
                    }
                } else {
                    break;
                }
            }
            {
                OpItem item;
                item.op    = op;
                item.unary = 0;
                item.fn    = NULL;
                op_push(opstack, &op_top, item);
            }
        }
    }

    /* 把栈里剩下的运算符依次弹出来算完 */
    while (op_top > 0) {
        OpItem item = opstack[--op_top];
        if (item.op == '(') {
            err_set(err, ERR_SYNTAX, ntok, "括号不匹配，缺少 ')'");
            return 0.0;
        }
        if (rpn_apply(item, &num, ntok, err) != 0) {
            return 0.0;
        }
    }

    if (num.top != 1) {
        err_set(err, ERR_SYNTAX, ntok, "表达式不完整");
        return 0.0;
    }
    return ns_pop(&num);
}

/* ============================================================
 *  求值调度 / 结果格式化 / 历史与统计
 * ============================================================ */

typedef enum { ENGINE_RD = 0, ENGINE_RPN = 1 } Engine;

static Engine g_engine      = ENGINE_RD;
static int    g_verify      = 0;   /* 是否启用双引擎交叉验证 */

/* 统计 */
static long g_total = 0;
static long g_ok    = 0;
static long g_fail  = 0;
static double g_time_ms = 0.0;

/* 历史（环形缓冲） */
typedef struct {
    char   expr[MAX_LINE];
    char   result[VALUE_LEN];
    double value;
    int    ok;
    time_t ts;
} HistEntry;

static HistEntry g_hist[MAX_HISTORY];
static int       g_hist_head  = 0;    /* 下一个写入位置 */
static int       g_hist_count = 0;

static void hist_add(const char *expr, const char *result, double value, int ok)
{
    HistEntry *h = &g_hist[g_hist_head];
    snprintf(h->expr,   MAX_LINE,  "%s", expr);
    snprintf(h->result, VALUE_LEN, "%s", result);
    h->value = value;
    h->ok    = ok;
    h->ts    = time(NULL);
    g_hist_head = (g_hist_head + 1) % MAX_HISTORY;
    if (g_hist_count < MAX_HISTORY) {
        g_hist_count++;
    }
}

/* 把 double 变成人看的字符串：整数不带小数点，小数去掉多余 0 */
static void format_value(double v, char *buf, size_t size)
{
    if (fabs(v) < 1e-12) {
        v = 0.0;                       /* 消灭 -0.000000 */
    }
    if (v == floor(v) && fabs(v) < 1e15) {
        snprintf(buf, size, "%lld", (long long)v);
    } else {
        snprintf(buf, size, "%.10g", v);
    }
}

/* 在错误位置下面画一个指示箭头 */
static void show_error_position(const char *expr, int pos)
{
    int i;
    int len = (int)strlen(expr);
    if (pos < 0) {
        pos = 0;
    }
    if (pos > len) {
        pos = len;
    }
    printf("%s", C(CLR_GREY));
    for (i = 0; i < pos; i++) {
        putchar(' ');
    }
    printf("%s^%s\n", C(CLR_RED), C(CLR_RESET));
}

/* 核心：求值一条表达式，返回 0 成功 / -1 失败（结果打印在内部） */
static int run_expression(const char *expr, double *out_value)
{
    Token   toks[MAX_TOKENS];
    ErrInfo err;
    char    text[VALUE_LEN];
    double  value = 0.0;
    int     ntok  = 0;
    clock_t t0, t1;

    err.code = ERR_NONE;
    err.pos  = 0;
    err.detail[0] = '\0';

    g_total++;

    if (tokenize(expr, toks, MAX_TOKENS, &err) < 0) {
        g_fail++;
        printf("%s错误%s：%s%s%s\n", C(CLR_RED), C(CLR_RESET),
               C(CLR_BOLD), err_headline(err.code), C(CLR_RESET));
        if (err.detail[0] != '\0') {
            printf("      %s%s%s\n", C(CLR_GREY), err.detail, C(CLR_RESET));
        }
        show_error_position(expr, err.pos);
        hist_add(expr, "错误", 0.0, 0);
        return -1;
    }

    while (toks[ntok].type != TK_END) {
        ntok++;
    }

    t0 = clock();
    if (g_engine == ENGINE_RD) {
        value = eval_rd(toks, ntok, &err);
    } else {
        value = eval_rpn(toks, ntok, &err);
    }
    t1 = clock();

    g_time_ms += (double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC;

    if (err.code != ERR_NONE) {
        g_fail++;
        printf("%s错误%s：%s%s%s\n", C(CLR_RED), C(CLR_RESET),
               C(CLR_BOLD), err_headline(err.code), C(CLR_RESET));
        if (err.detail[0] != '\0') {
            printf("      %s%s%s\n", C(CLR_GREY), err.detail, C(CLR_RESET));
        }
        show_error_position(expr, err.pos);
        hist_add(expr, "错误", 0.0, 0);
        return -1;
    }

    /* 交叉验证：两个引擎各算一遍，比对结果 */
    if (g_verify) {
        ErrInfo err2;
        double v2;

        err2.code = ERR_NONE;
        err2.pos = 0;
        err2.detail[0] = '\0';
        v2 = eval_rpn(toks, ntok, &err2);
        if (err2.code == ERR_NONE) {
            double diff  = fabs(v2 - value);
            double scale = fabs(value) > 1.0 ? fabs(value) : 1.0;
            if (diff / scale > 1e-9) {
                printf("%s警告%s：两个引擎结果不一致  RD=%.10g  RPN=%.10g\n",
                       C(CLR_YELL), C(CLR_RESET), value, v2);
            } else {
                printf("%s✓%s  双引擎交叉验证通过 (%.10g)\n",
                       C(CLR_GREEN), C(CLR_RESET), value);
            }
        } else {
            printf("%s提示%s：RPN 引擎无法处理该表达式（%s），跳过交叉验证\n",
                   C(CLR_YELL), C(CLR_RESET), err_headline(err2.code));
        }
    }

    format_value(value, text, sizeof(text));
    g_ok++;
    printf("%s= %s%s%s\n", C(CLR_CYAN), C(CLR_BOLD), text, C(CLR_RESET));
    *out_value = value;
    hist_add(expr, text, value, 1);
    return 0;
}

/* --------------------------------------------------------- REPL 命令 */

static void print_help(void)
{
    printf("\n%s%s四则运算计算器 —— 命令帮助%s\n", C(CLR_BOLD), C(CLR_CYAN), C(CLR_RESET));
    printf("%s  表达式      直接输入即可计算，例如 (2+3)*4.5%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  help        显示这份帮助%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  vars        查看当前所有变量%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  set x 表达式   定义变量，例如 set r 3+4%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  hist [条数]  查看历史记录%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  stats       统计信息（次数、成功率、耗时）%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  engine rd|rpn  切换求值引擎%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  verify on|off  双引擎交叉验证开关%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  color on|off  彩色输出开关%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  bench       性能基准测试%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  demo        演示模式%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  clear       清空变量与历史%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("%s  quit        退出程序%s\n", C(CLR_GREY), C(CLR_RESET));
    printf("\n");
}

static void print_vars(void)
{
    int i;
    if (g_var_count == 0) {
        printf("%s（还没有定义任何变量）%s\n", C(CLR_GREY), C(CLR_RESET));
        return;
    }
    printf("%s%-16s %s%s\n", C(CLR_BOLD), "变量名", "值", C(CLR_RESET));
    for (i = 0; i < g_var_count; i++) {
        char text[VALUE_LEN];
        format_value(g_vars[i].value, text, sizeof(text));
        printf("  %-16s %s%s%s\n", g_vars[i].name, C(CLR_GREEN), text, C(CLR_RESET));
    }
}

static void print_hist(int limit)
{
    int i;
    int show = g_hist_count;
    int start;

    if (show == 0) {
        printf("%s（历史记录为空）%s\n", C(CLR_GREY), C(CLR_RESET));
        return;
    }
    if (limit > 0 && limit < show) {
        show = limit;
    }
    start = (g_hist_head - show + MAX_HISTORY) % MAX_HISTORY;

    printf("%s%-4s %-34s %s%s\n", C(CLR_BOLD), "序号", "表达式", "结果", C(CLR_RESET));
    for (i = 0; i < show; i++) {
        int idx = (start + i) % MAX_HISTORY;
        printf("  %-3d %s%-33s%s %s%s%s\n", i + 1, C(CLR_GREY),
               g_hist[idx].expr, C(CLR_RESET),
               g_hist[idx].ok ? C(CLR_GREEN) : C(CLR_RED),
               g_hist[idx].result, C(CLR_RESET));
    }
}

static void print_stats(void)
{
    double avg = (g_total > 0) ? g_time_ms / (double)g_total : 0.0;
    double rate = (g_total > 0) ? (double)g_ok * 100.0 / (double)g_total : 0.0;

    printf("%s%s统计信息%s\n", C(CLR_BOLD), C(CLR_CYAN), C(CLR_RESET));
    printf("  表达式总数 : %ld\n", g_total);
    printf("  成功       : %ld  (%s%.1f%%%s)\n", g_ok, C(CLR_GREEN), rate, C(CLR_RESET));
    printf("  失败       : %ld\n", g_fail);
    printf("  总耗时     : %.3f ms\n", g_time_ms);
    printf("  平均耗时   : %.6f ms\n", avg);
    printf("  当前引擎   : %s\n", g_engine == ENGINE_RD ? "递归下降 (RD)" : "调度场法 (RPN)");
    printf("  交叉验证   : %s\n", g_verify ? "开启" : "关闭");
    printf("\n");
}

static void run_bench(void)
{
    const char *expr = "2*(3+4)/(10-5)+sqrt(16)-1";
    int  i;
    int  n = 20000;
    clock_t t0, t1;
    double v = 0.0;

    printf("%s性能基准测试%s  表达式：%s  次数：%d\n",
           C(CLR_BOLD), C(CLR_RESET), expr, n);

    t0 = clock();
    for (i = 0; i < n; i++) {
        Token  toks[MAX_TOKENS];
        ErrInfo err;
        int    cnt = 0;
        err.code = ERR_NONE;
        err.pos = 0;
        err.detail[0] = '\0';
        if (tokenize(expr, toks, MAX_TOKENS, &err) >= 0) {
            while (toks[cnt].type != TK_END) {
                cnt++;
            }
            v = eval_rd(toks, cnt, &err);
        }
    }
    t1 = clock();

    printf("  递归下降 RD : %.3f ms  (%.0f 次/秒)  结果 %.10g\n",
           (double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC,
           (double)n / ((double)(t1 - t0) / CLOCKS_PER_SEC + 1e-9), v);

    t0 = clock();
    for (i = 0; i < n; i++) {
        Token  toks[MAX_TOKENS];
        ErrInfo err;
        int    cnt = 0;
        err.code = ERR_NONE;
        err.pos = 0;
        err.detail[0] = '\0';
        if (tokenize(expr, toks, MAX_TOKENS, &err) >= 0) {
            while (toks[cnt].type != TK_END) {
                cnt++;
            }
            v = eval_rpn(toks, cnt, &err);
        }
    }
    t1 = clock();

    printf("  调度场 RPN  : %.3f ms  (%.0f 次/秒)  结果 %.10g\n",
           (double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC,
           (double)n / ((double)(t1 - t0) / CLOCKS_PER_SEC + 1e-9), v);
    printf("\n");
}

static void run_demo(void)
{
    static const char *cases[] = {
        "1 + 2 * 3",
        "(1 + 2) * 3",
        "8 / 4 * 2",
        "2 ^ 3 ^ 2",
        "17 % 5",
        "1.5 + 2.5 * 4",
        "-3 * (1 + 2)",
        "sqrt(16) + abs(-5)",
        "10 / (3 - 3)"
    };
    int i;
    double v;

    printf("%s%s演示模式%s\n\n", C(CLR_BOLD), C(CLR_CYAN), C(CLR_RESET));
    for (i = 0; i < (int)(sizeof(cases) / sizeof(cases[0])); i++) {
        printf("  %-22s ", cases[i]);
        fflush(stdout);
        if (run_expression(cases[i], &v) == 0) {
            /* 结果已经打印过了，这里不重复 */
        }
    }
    printf("\n");
}

/* 处理 SET 命令：set 名字 表达式 */
static int handle_set(char *line)
{
    char  name[NAME_LEN];
    char  rest[MAX_LINE];
    char *p = line + 3;      /* 跳过 "set" */
    char *sp;
    double v;

    while (*p == ' ') {
        p++;
    }
    sp = p;
    while (*sp != '\0' && *sp != ' ') {
        sp++;
    }
    if (sp == p) {
        printf("%s用法：set 变量名 表达式，例如 set r 3+4%s\n",
               C(CLR_RED), C(CLR_RESET));
        return -1;
    }
    {
        int len = (int)(sp - p);
        if (len >= NAME_LEN) {
            len = NAME_LEN - 1;
        }
        memcpy(name, p, (size_t)len);
        name[len] = '\0';
    }
    while (*sp == ' ') {
        sp++;
    }
    snprintf(rest, sizeof(rest), "%s", sp);

    if (rest[0] == '\0') {
        printf("%s用法：set 变量名 表达式，例如 set r 3+4%s\n",
               C(CLR_RED), C(CLR_RESET));
        return -1;
    }
    if (run_expression(rest, &v) != 0) {
        return -1;
    }
    if (var_set(name, v) != 0) {
        printf("%s变量数量已达上限（%d）%s\n", C(CLR_RED), MAX_VARS, C(CLR_RESET));
        return -1;
    }
    printf("%s变量 %s = %s 已定义%s\n", C(CLR_GREEN), name, C(CLR_BOLD), C(CLR_RESET));
    return 0;
}

/* 判断一个词是否是命令 */
static int is_command(const char *line, const char *cmd)
{
    size_t len = strlen(cmd);
    if (strncmp(line, cmd, len) != 0) {
        return 0;
    }
    return line[len] == '\0' || line[len] == ' ';
}

/* ------------------------------------------------------------ 主函数 */

static void print_banner(void)
{
    printf("%s", C(CLR_RESET));
    printf("  ╔══════════════════════════════════════════════════════╗\n");
    printf("  ║  %s四则运算计算器 v2.0%s                              ║\n",
           C(CLR_BOLD), C(CLR_RESET));
    printf("  ║  递归下降 + 调度场法 双引擎 · 支持变量与数学函数      ║\n");
    printf("  ║  输入表达式直接计算，输入 %shelp%s 查看命令           ║\n",
           C(CLR_CYAN), C(CLR_RESET));
    printf("  ╚══════════════════════════════════════════════════════╝\n");
    printf("\n");
}

int main(void)
{
    char   line[MAX_LINE];
    double value = 0.0;

    console_init();
    print_banner();

    /* 预置几个常用常量，省得用户每次都输 */
    var_set("pi", 3.14159265358979323846);
    var_set("e",  2.71828182845904523536);

    while (1) {
        printf("%s>%s ", C(CLR_CYAN), C(CLR_RESET));
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n%s再见%s\n", C(CLR_CYAN), C(CLR_RESET));
            break;
        }
        /* 去掉行尾换行 */
        {
            size_t n = strlen(line);
            while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) {
                line[--n] = '\0';
            }
        }
        /* 去掉行首空格 */
        {
            char *p = line;
            while (*p == ' ' || *p == '\t') {
                p++;
            }
            if (p != line) {
                memmove(line, p, strlen(p) + 1);
            }
        }

        if (line[0] == '\0') {
            continue;
        }

        /* ---- 命令分支 ---- */
        if (is_command(line, "quit") || is_command(line, "exit")) {
            break;
        } else if (is_command(line, "help") || strcmp(line, "?") == 0) {
            print_help();
        } else if (is_command(line, "vars")) {
            print_vars();
        } else if (is_command(line, "set")) {
            handle_set(line);
        } else if (is_command(line, "hist")) {
            int n = 0;
            if (sscanf(line + 4, "%d", &n) != 1) {
                n = 0;
            }
            print_hist(n);
        } else if (is_command(line, "stats")) {
            print_stats();
        } else if (is_command(line, "engine")) {
            if (strstr(line, "rpn") != NULL) {
                g_engine = ENGINE_RPN;
                printf("%s已切换到调度场法 (RPN)%s\n", C(CLR_GREEN), C(CLR_RESET));
            } else if (strstr(line, "rd") != NULL) {
                g_engine = ENGINE_RD;
                printf("%s已切换到递归下降 (RD)%s\n", C(CLR_GREEN), C(CLR_RESET));
            } else {
                printf("%s用法：engine rd|rpn%s\n", C(CLR_RED), C(CLR_RESET));
            }
        } else if (is_command(line, "verify")) {
            if (strstr(line, "on") != NULL) {
                g_verify = 1;
                printf("%s已开启双引擎交叉验证%s\n", C(CLR_GREEN), C(CLR_RESET));
            } else if (strstr(line, "off") != NULL) {
                g_verify = 0;
                printf("%s已关闭双引擎交叉验证%s\n", C(CLR_YELL), C(CLR_RESET));
            } else {
                printf("%s用法：verify on|off%s\n", C(CLR_RED), C(CLR_RESET));
            }
        } else if (is_command(line, "color")) {
            if (strstr(line, "off") != NULL) {
                g_color = 0;
            } else if (strstr(line, "on") != NULL) {
                g_color = 1;
            } else {
                printf("%s用法：color on|off%s\n", C(CLR_RED), C(CLR_RESET));
            }
        } else if (is_command(line, "bench")) {
            run_bench();
        } else if (is_command(line, "demo")) {
            run_demo();
        } else if (is_command(line, "clear")) {
            var_clear();
            g_hist_head  = 0;
            g_hist_count = 0;
            g_total = g_ok = g_fail = 0;
            g_time_ms = 0.0;
            printf("%s已清空变量、历史和统计%s\n", C(CLR_GREEN), C(CLR_RESET));
        } else {
            /* ---- 不是命令，当成表达式求值 ---- */
            run_expression(line, &value);
        }
    }

    return 0;
}

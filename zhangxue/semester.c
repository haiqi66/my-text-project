#include<stdio.h>
#include<ctype.h>
#define SIZE 256
typedef enum{
    NUM,ADD,SUB,MUL,DIV,LP,RP,END,ERROR
}Type;
typedef struct{
    Type type;
    double value;
}Token;
typedef enum {
    NONE,GRA,PAR,DIVZORE,MORE
}Error;
typedef struct
{const char *p;
}Lexer;
typedef struct{
    Lexer lx;
    Token tok;
    Error error;
}Parse;
static void lex_init(Lexer *lx,const char *text);
static Token lex_next(Lexer *lx);
static void next_tok(Parse *p);
static double parse_factor(Parse *p);
static double parse_term(Parse *p);
static double parse_expression(Parse *p);
Error calc(const char *text,double *out);
static const char *err_text(Error e);

/* 该函数初始化词法器 lx，让它从字符串 text 的第一个字符开始读；
   其中 text 必须是以 '\0' 结尾的字符串，调用后 lx 才能传给 lex_next 使用 */
static void lex_init(Lexer *lx,const char *text){
    lx->p=text;
}

/* 该函数从 lx 当前位置读出一个 Token 并返回，同时把读取位置推进到该 Token 之后；
   其中空白字符会被自动跳过，读到 '\0' 或 '\n' 时返回类型为 END 的 Token，
   读到无法识别的字符时返回类型为 ERROR 的 Token */
static Token lex_next(Lexer *lx){
    Token t={ERROR,0.0};//分别给type赋ERROR,给value赋0.0
    while (isspace((unsigned char)*lx->p))
    {lx->p++;
        /* code */
    }
    if(*lx->p=='\0' || *lx->p=='\n'){
        t.type=END;
        return t;

    }
    if(isdigit((unsigned char)*lx->p)){
        double value=0.0;
        double frac=0.1;
        int has_digit=0;
        while (*lx->p>='0' && *lx->p<='9')
        {value=value*10+(*lx->p-'0');
            lx->p++;
            has_digit=1;
            /* code */
        }
        if(*lx->p=='.'){
            lx->p++;
            while (*lx->p>='0' && *lx->p<='9')
            {value = value+(*lx->p-'0')*frac;
                frac=frac/10;
                lx->p++;
                has_digit=1;
                /* code */
            }

        }
        if(has_digit){
            t.type=NUM;
            t.value=value;
        }
        return t;
    }
    switch(*lx->p){
        case '+':t.type=ADD;break;
        case '-': t.type = SUB; break;
        case '*': t.type = MUL; break;
        case '/': t.type = DIV; break;
        case '(': t.type =LP;  break;
        case ')': t.type = RP;  break;
        default:  t.type = ERROR; break;
    }
    lx->p++;
    return t;
}

/* 该函数让 p 丢弃当前 token 并读入下一个，用于"吃掉"已经处理完的符号；
   其中 p 必须是已经初始化过的 Parse，调用后 p->tok 即为新的当前 token */
static void next_tok(Parse *p){
    p->tok=lex_next(&p->lx);
}

/* 该函数返回一个因子的值，因子可以是数字、括号表达式或带负号的因子；
   其中调用前 p->tok 必须已经指向该因子的第一个 token，
   解析成功后 p->tok 停在因子之后，出错时设置 p->error 并返回 0.0 */
static double parse_factor(Parse *p){
    if(p->error){
        return 0.0;
    }
    if(p->tok.type==SUB){
        next_tok(p);
        return -parse_factor(p);
    }
    if(p->tok.type==NUM){
        double v=p->tok.value;
        next_tok(p);
        return v;
    }
    if(p->tok.type==LP){
        double v;
        next_tok(p);
        v=parse_expression(p);
        if(p->error){
            return 0.0;

        }
        if(p->tok.type!=RP){
            p->error=PAR;
            return 0.0;
        }
        next_tok(p);
        return v;
    }
    p->error=GRA;
    return 0.0;
}

/* 该函数返回一段乘除表达式的值，如 2*3/4，多个运算符按从左到右计算；
   其中乘除优先级高于加减，遇到 '+'、'-'、')' 或结束时自动停下，
   除数为 0 时设置 p->error 为 DIVZORE 并返回 0.0 */
static double parse_term(Parse *p){
     double value = parse_factor(p);
    while(!p->error){
        Type op = p->tok.type;
        double right;
        if(op!=MUL && op!=DIV) break;
        next_tok(p);
        right = parse_factor(p);
        if(p->error) return 0.0;
        if(op==DIV){
            if(right==0.0){
                p->error = DIVZORE;
                return 0.0;
            }
            value = value/right;
        }else{
            value = value*right;
        }
    }
    return value;
}

/* 该函数返回一整个加减表达式的值，如 1+2*3，内部会先调用 parse_term 处理乘除；
   其中括号内的表达式也通过调用本函数计算，遇到 ')' 或结束时自动停下，
   调用前 p->error 必须为 NONE，否则直接返回已算出的部分值 */
static double parse_expression(Parse *p){
   double value = parse_term(p);
    while(!p->error){
        Type op = p->tok.type;
        double right;
        if(op!=ADD && op!=SUB) break;
        next_tok(p);
        right = parse_term(p);
        if(p->error) return 0.0;
        if(op==ADD) value = value+right;
        else            value = value-right;
    }
    return value;
}

/* 该函数计算字符串 text 中整个表达式的值，是外部唯一需要调用的函数；
   其中计算成功时返回 NONE 并把结果写入 *out，失败时返回错误码且不修改 *out，
   用法为 double r; if(calc("1+2*3",&r)==NONE) 此时 r 为 7 */
Error calc(const char *text, double *out){
    Parse p;
    double v;
    lex_init(&p.lx, text);
    p.error = NONE;
    next_tok(&p);
    if(p.tok.type==END) return GRA;
    v = parse_expression(&p);
    if(p.error) return p.error;
    if(p.tok.type!=END) return MORE;
    *out = v;
    return NONE;
}

/* 该函数返回错误码 e 对应的中文提示字符串，可直接用于 printf；
   其中 e 为 calc 的返回值，传入 NONE 以外的错误码才有实际意义 */
static const char *err_text(Error e){
    switch(e){
    case DIVZORE: return "除数不能为零。";
    case PAR:   return "括号不匹配。";
    case MORE:   return "表达式中含有多余字符。";
    default:          return "表达式输入错误。";
    }
}
int main(void){
    char expr[SIZE];
    double result;
    Error err;
    printf("请输入你想计算的表达式：");
    if(fgets(expr,sizeof(expr),stdin)==NULL) return 1;
    err = calc(expr,&result);
    if(err==NONE) printf("%.10g\n",result);
    else              printf("%s\n",err_text(err));
    return 0;
}

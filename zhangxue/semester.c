/*
  记录人：王明博
  时间跨度：2026-11 至 2026-12-07
*/
#include<stdio.h>//包含printf
#include<ctype.h>//包含isdigital,isspace ，isalpha来判断是否为数字和空格和字母
#include<string.h>//新增：strlen 和 strncpy，用于读命令行参数
#include<math.h>//内有cos/sin/log/exp 的数学函数
#define SIZE 256
#define FSIZE 8
typedef enum{
    NUM,ADD,SUB,MUL,DIV,LP,RP,END,ERROR,FUNC
}Type;
typedef struct{
    Type type;
    double value;//这里的value不是结果而是当前那个token的字面数字。
    char name[FSIZE];
}Token;//这里的Token可以读入当前的字符类型，从而使函数根据不同类型做不同的事情。
typedef enum{
    NONE,GRA,PAR,DIVZORE,MORE
}Error;
typedef struct{
    const char *p;
}Lexer;
typedef struct{
    Lexer lx;
    Token tok;
    Error error;
    int debug;
}Parse;
/* 该函数使lx初始化，让它从字符串的第一个字符开始读；
   无返回值*/
static void lex_init(Lexer *lx,const char *text);
/* 此函数从lx当前位置读出一个字符并返回，同时把读取位置推进到该字符之后；
   其中空白字符会被自动跳过，读到'\0'或'\n'时返回END
   读到无法识别的字符时返回ERROR*/
static Token lex_next(Lexer *lx);
/* 该函数让p丢弃当前token并读入下一个，
   其中 p 必须是已经初始化过的Parse，调用后p->tok即为新的token */
static void next_tok(Parse *p);
/*这个函数是返回一个因子的值，这个因子可以是数字，括号，带负号的字符，函数；
   其中调用前p->tok必须已经指向该因子的第一个token，
   解析成功后p->tok停在因子之后，出错时设置p->error并返回0.0 */
static double parse_factor(Parse *p);
/* 该函数返回一段乘除表达式的值，多个运算符按从左到右计算；
   遇到 '+'、'-'、')' 或结束时自动停下，
   除数为 0 时设置 p->error为DIVZORE并返回 0.0 */
static double parse_term(Parse *p);
/* 该函数返回一整个加减表达式的值，内部会先调用 parse_term 处理乘除；
   其中括号内的表达式也通过调用本函数计算，遇到 ')' 或结束时自动停下，
   调用前 p->error 必须为NONE，否则直接返回已算出的部分值 */
static double parse_expression(Parse *p);
/* 该函数计算并返回字符串中整个表达式的值
   其中计算成功时返回NONE并把结果写入*out，失败时返回错误码且不修改*out,
    */
Error calc(const char *text,double *out,int debug);
/* 该函数返回错误码e对应的中文提示字符串，可直接用于 printf；
   其中e为calc的返回值，传入NONE以外的错误码才有实际意义 */
static const char *err_text(Error e);
/* 该函数返回类型 t 的名字字符串，供调试模式打印Token时用 */
static const char *type_name(Type t);

static void lex_init(Lexer *lx,const char *text){
    lx->p=text;
}
/* 此函数从lx当前位置读出一个字符并返回，同时把读取位置推进到该字符之后；
   其中空白字符会被自动跳过，读到'\0'或'\n'时返回END
   读到无法识别的字符时返回ERROR*/
static Token lex_next(Lexer *lx){
    Token t={ERROR,0.0,""};//分别给type赋ERROR,给value赋0.0
    while (isspace((unsigned char)*lx->p))
    {lx->p++;
    }
    if(*lx->p=='\0' || *lx->p=='\n'){
        t.type=END;
        return t;
    }
    if(*lx->p=='e' && lx->p[1]=='^'){
        t.type=FUNC;
        strcpy(t.name,"exp");
        lx->p+=2;
        return t;
    }
   
    if(isalpha((unsigned char)*lx->p)){
        int n=0;
        while(isalpha((unsigned char)*lx->p) && n<FSIZE-1){
            t.name[n++]=*lx->p++;
        }
        t.name[n]='\0';
        t.type=FUNC;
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
        case '+': t.type = ADD; break;
        case '-': t.type = SUB; break;
        case '*': t.type = MUL; break;
        case '/': t.type = DIV; break;
        case '(': t.type = LP;  break;
        case ')': t.type = RP;  break;
        default : t.type = ERROR; break;
    }
    lx->p++;
    return t;
}
static const char *type_name(Type t){
    switch(t){
        case NUM:return "NUM";  case ADD:return "ADD";  case SUB:return "SUB";
        case MUL:return "MUL";  case DIV:return "DIV";  case LP:return "LP";
        case RP:return "RP";    case END:return "END";  case FUNC:return "FUNC";/*新增*/
        default:return "ERROR";
    }
}
/* 该函数让p丢弃当前token并读入下一个，
   其中 p 必须是已经初始化过的Parse，调用后 p->tok 即为新的token */
static void next_tok(Parse *p){
    p->tok=lex_next(&p->lx);
      if(p->debug){
        printf("[token] %s",type_name(p->tok.type));
        if(p->tok.type==NUM) printf("(%.10g)",p->tok.value);
        putchar('\n');
    }
}
//可以看作每读入一个左括号就递归一次，每读入一个右括号就返回一次
//（不过这里的递归factor→expression→term→factor 的递归环。不是 factor 直接调自己）
//返回也是expression先返回给term在返回给factor
/*这个函数是返回一个因子的值，这个因子可以是数字，括号，带负号的东西，函数；
   其中调用前p->tok必须已经指向该因子的第一个token，
   解析成功后p->tok停在因子之后，出错时设置p->error并返回 0.0 */
static double parse_factor(Parse *p){
        if(p->debug>=2)
        {printf("call factor, tok=%s\n",type_name(p->tok.type));}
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
    /*新增：函数。有括号就吃整个表达式，没括号就吃一个因子（为 e^2 服务）*/
    if(p->tok.type==FUNC){
        char name[FSIZE];
        double v;
        strcpy(name,p->tok.name);
        next_tok(p);
        if(p->tok.type==LP){
            next_tok(p);
            v=parse_expression(p);
            if(p->error) return 0.0;
            if(p->tok.type!=RP){
                p->error=PAR;
                return 0.0;
            }
            next_tok(p);
        }else{
            v=parse_factor(p);
            if(p->error) return 0.0;
        }
        if(strcmp(name,"cos")==0) return cos(v);
        if(strcmp(name,"sin")==0) return sin(v);
        if(strcmp(name,"log")==0) return log(v);
        if(strcmp(name,"exp")==0) return exp(v);
        p->error=GRA;
        return 0.0;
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
       if(p->debug>=2) printf("call term, tok=%s\n",type_name(p->tok.type));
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
    if(p->debug>=2) printf("call expression, tok=%s\n",type_name(p->tok.type));
   double value = parse_term(p);
    while(!p->error){
        Type op = p->tok.type;
        double right;
        if(op!=ADD && op!=SUB) break;
        next_tok(p);
        right = parse_term(p);
        if(p->error) {
            return 0.0;
        }
        if(op==ADD) {
            value = value+right;
        }
        else{
            value = value-right;
        }
    }

    return value;
}

/* 该函数计算字符串text中整个表达式的值
   其中计算成功时返回 NONE 并把结果写入 *out，失败时返回错误码且不修改 *out，
   用法为 double r; if(calc("1+2*3",&r)==NONE) 此时r为 7 */
Error calc(const char *text, double *out,int debug){
    Parse p;
    double v;
    lex_init(&p.lx, text);
    p.error = NONE;
     p.debug = debug;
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
    case DIVZORE:return "除数不能为零。";
    case PAR:return "括号不匹配。";
    case MORE:return "表达式中含有多余字符。";
    default:return "表达式输入错误。";
    }
}
int main(int argc,char **argv){
    char arr[SIZE];
    double result;
    Error err;
    int debug=0;
    if(argc>1 && argv[1][0]=='-' && argv[1][1]=='d'){
                debug=(int)strlen(argv[1])-1;   /* -d 为1，-dd 为2 */
        if(argc<3){ printf("用法：%s -d \"表达式\"\n",argv[0]); return 1; }
        strncpy(arr,argv[2],sizeof(arr)-1);
        arr[sizeof(arr)-1]='\0';
    }else{ 
        printf("请输入你想计算的表达式：");
        if(fgets(arr,sizeof(arr),stdin)==NULL) {
            return 1;
            }}
    err = calc(arr,&result,debug);
    if(err==NONE) {
        printf("%.10g\n",result);
    }
    else{
        printf("%s\n",err_text(err));
    }
    return 0;
}

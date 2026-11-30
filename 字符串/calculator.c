#include<stdio.h>
#include<ctype.h>
#define SIZE 256

typedef struct{
    int error;
    const char* p;
}Parse;

static void skip_space(Parse *s);
static double parse_number(Parse *s);//读入数字
static double parse_expression(Parse *s);//在*，/后进行+，-的运算
static double parse_factor(Parse *s);//处理（），-
static double parse_term(Parse *s);//处理*，/

static void skip_space(Parse *s){
    while(isspace((unsigned char)*s->p)){
        s->p++;
    }
}

static double parse_number(Parse *s){
    double value = 0.0;
    double frac = 0.1;
    int has_digit = 0;
    while(*s->p>='0' && *s->p<='9'){
        value = value*10+(*s->p-'0');
        s->p++;
        has_digit = 1;
    }
    if(*s->p == '.'){
        s->p++;
        while(*s->p>='0' && *s->p<='9'){
            value = value + (*s->p-'0')*frac;
            frac = frac/10;
            s->p++;
            has_digit = 1;
        }
    }
    if(has_digit == 0){
        s->error = 1;
    }
    return value;
}

static double parse_factor(Parse *s){
    double value;
    skip_space(s);
    if (*s->p == '('){
        s->p++;
        value = parse_expression(s);
        skip_space(s);
        if(*s->p != ')'){
            if(s->error==0){
                s->error = 1;}
            return 0.0;
        }
        s->p++;
        return value;
    }
    else if (*s->p == '-'){
        s->p++;
        return -parse_factor(s);
    }
    else {
        return parse_number(s);
    }
}

static double parse_term(Parse *s){
    double value = parse_factor(s);
    for(;;){
        skip_space(s);
        if(s->error){
            return 0.0;
        }
        if(*s->p == '*'){
            s->p++;
            value = value*parse_factor(s);
        }
        else if(*s->p == '/'){
            s->p++;
            double divisor = parse_factor(s);
            if(s->error){
                return 0.0;
            }
            if(divisor == 0.0){
                s->error =2;
                return 0.0;
            }
            value = value / divisor;
        }else{
            break;// 遇到加减号就交回上层处理
        }
    }
    return value;
}

static double parse_expression(Parse *s){
    double value = parse_term(s);
    for(;;){
        skip_space(s);
        if(s->error){
            return 0.0;
        }
        if(*s->p=='+'){
            s->p++;
            value = value +parse_term(s);
        }
        else if(*s->p == '-'){
            s->p++;
            value = value - parse_term(s);
        }else{
            break;
        }
    }
    return value;
}

int main(void){
    char expr[SIZE];
    double result;
    Parse s;

    printf("请输入你想计算的表达式：");
    if(fgets(expr,sizeof(expr),stdin)==NULL){
        return 1;
    }

    s.p = expr;
    s.error = 0;

    result = parse_expression(&s);
    skip_space(&s);

    if(s.error == 2){
        printf("除数不能为零。\n");
    }else if(s.error == 1){
        printf("表达式输入错误。\n");
    }else if(*s.p != '\0' && *s.p != '\n'){
        printf("表达式中含有多余字符。\n");
    }else{
        printf("%.10g\n",result);
    }
    return 0;
}

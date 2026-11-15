#include<stdio.h>
#include<ctype.h>
static const char *p;
static int error;
static void skip_space(){
    while(isspace((unsigned char)*p)){
        p++;
    }
}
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
static double parse_expression(void);
static double parse_factor(void){
    double value;
    skip_space();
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
            }else{
                break;
            }
        
    }
    return value;
}
static double parse_expression(void){
    double value = parse_term();
    for(;;){
        skip_space();
        if(error){
            return 0.0;
        }
        if(*p=='+'){
            p++;
            value = value +parse_term();
        }
        else if(*p == '-'){
            p++;
            value = value - parse_term();
        }else{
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
    result = parse_expression();
    skip_space();
    if(error == 2){
        printf("除数不能为零。\n");
    
    }else if(error == 1){
        printf("表达式输入错误。\n");

    }else if(*p != '\0' && *p != '\n'){
        printf("表达式中含有多余字符。\n");
    }else{
        printf("%.10g\n",result);
    }
    return 0;
}

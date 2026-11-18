#include<stdio.h>
#include<string.h>
//putchar getchar返回都是int
int main(int argc,char const *argv[]){//*argv[]是能贮存字符串的数组指针，它的每个单元可以存字符串
    //同时char *argv 和char argv[]类似它的每个单元存的是字母
    int ch;
    while ((ch=getchar())!=EOF)
    {putchar(ch);
        /* code */
    }
    
    printf("EOF\n");
    
    return 0;
}
#include<stdio.h>

    struct 
    {int x;
        int y;
        /* data */
    }p1,p2;
    
int main(int argc,const char *argv[]){
    struct date                 //struct {
    {int month;                 // int month;
        int day;                //  int day;
        int year;               //int year;
    };                          //}p1,p2;
    //struct date p1,p2;         //p1和p2都是一种无名结构，里面有month和day，year
    //p1和p2都是date，里面有month和day，year的值
    struct date today;
    
    today.month=07;//.用于访问结构里的成员
    today.day=31;
    today.year=2026;//也能通过struct date today{07，31，2026}；来赋值
    struct date thismonth={.month = 7,.year = 2026
        /* data */
    };
    
   
    
    printf("Today is %d-%d-%d.\n",today.year,today.month,today.day);//%i与%d类似，但%i可以识别其他的类型如16进制，8进制
    printf("This month is = %d-%d-%d\n",thismonth.year,thismonth.month,thismonth.day);//没给的值被认为使0；
    
    return 0;
}

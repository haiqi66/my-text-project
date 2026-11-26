#include<stdio.h>

struct time {
    int hour;
    int minutes;
    int seconds;
    /* data */
};
struct time timeUpdate(struct time now);




int main(void){
    struct time testTime[5]={//testTime这个数组的每个单元都是一个time类型
        {11,59,59},{12,0,0},{1,29,59},{23,29,29},{19,12,27}//{11，59，59}中11给hour，59给minutes，59给seconds
    };
    int i;
    for(i=0;i<5;++i){
        printf("Time is %.2i:%2.i:%.2i\n",testTime[i].hour,testTime[i].minutes,testTime[i].seconds);
   
    testTime[i]=timeUpdate(testTime[i]);
    printf("one second later is%.2d:%.2d:%.2d\n",testTime[i].hour,testTime[i].minutes,testTime[i].seconds);

    }
    return 0;
}
struct time timeUpdate(struct time now)
{
    ++now.seconds;
    if(now.seconds==60){
        now.seconds=0;
        now.minutes=now.minutes+1;
        if(now.minutes==60){
            now.minutes=0;
            ++now.hour;
            if(now.hour==24){
                now.hour=0;
            }
        }
    }
    return now;//这里的return now必不可少。
};

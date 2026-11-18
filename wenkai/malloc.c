#include<stdio.h>
#include<stdlib.h>//使用malloc函数要包含这个库
int main(void){
    int number;
    int *a;
    int i;
    printf("输入数量：");
    scanf("%d",&number);
    //int a[number];仅在C99里存在；
    //malloc申请了sizeof（类型）大小的内存，用于元素个数未知（注意使用完成后要free）
    a=(int*)malloc(number*sizeof(int));//这里的malloc返回为void。而a为int所以要将malloc的返回值的类型强制转化为int
    for(i=0;i<number;i++){
        scanf("%d",&a[i]);
    }
    for(i=number-1;i>=0;i--){
        printf("%d",a[i]);

    }
    printf("\n");
    free(a);

    return 0;
}
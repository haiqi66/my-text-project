
#include <stdio.h>
 void find_max(int *arr,int n,int *pos){
    int a=0;*pos=0;
    for(a=1;a<n;a++){
        if(arr[a]>arr[*pos]){*pos=a;} 
    
    }
    
}

int main(void) {
    int arr[100];
    int n, pos;
    scanf("%d",&n);
   
    int i=0;
    for(i=0;i<n;i++)
    {scanf("%d",&arr[i]);}
                
        find_max(arr,n,&pos);

   
        printf("最大值：%d\n",arr[pos]);
    
        printf("下标：%d",pos);
    return 0;
}
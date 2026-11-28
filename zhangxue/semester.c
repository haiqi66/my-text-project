#include<stdio.h>
int main(void){
int arr[]={2,9,8,7,6,5};
int i,j;
int n=sizeof(arr)/sizeof(arr[0]);
int temp;
for(i=1;i<n;i++){
  temp=arr[i];//
  j=i-1;
  while (j>=0 && arr[j]>temp)
  {arr[j+1]=arr[j];//大的值向下一格移动
    j--;
   // arr[j+1]=temp;这种写法也行，但并不标准
  }
  arr[j+1]=temp;//标准写法
}
for(i=0;i<n;i++){
    printf("%d ",arr[i]);
}

printf("\n");
    return 0;
}
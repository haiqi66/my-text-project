#include<stdio.h>
void shellsort(int arr[],int n){
    int gap;
    for( gap =n/2;gap>0;gap=gap/2){
        for(int i=gap;i<n;i++){
            int temp=arr[i];
            int j=i-gap;
            while (j>=0 && arr[j]>temp)
            {arr[j+gap]=arr[j];
                j=j-gap;
                /* code */
            }
            arr[j+gap]=temp;
        }
    }
}
void printarray(int arr[],int n){
    
    for(int i=0;i<n;i++){

        printf("%d",arr[i]);
    }
    printf("\n");
}
int main(){
int arr[]={2,4,6,1,8,3,9,4,2};
int n=sizeof(arr)/sizeof(arr[0]);
printarray(arr,n);
shellsort(arr,n);
printarray(arr,n);
   return 0;
}
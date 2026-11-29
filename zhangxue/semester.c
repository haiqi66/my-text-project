//p6.3
#include<stdio.h>
int main(){
char str[3][80];//用char是因为它代表字符：如'2','a'
int i,j,c;
int number=0,space=0,letter=0;
for(i=0;i<3;i++){
    scanf("%s",str[i]);
}
for(i=0;i<3;i++){
    for(j=0;str[i][j]!='\0';j++){
        c=str[i][j];
        if(c>='0' && c<='9'){
            number++;
        }else if(c>='a'&& c<='z' || c>='A' && c<='Z'){
            letter++;
        }else{
            space++;
        }
    }
}
printf("%d %d %d \n",number,letter,space);
    return 0;
}
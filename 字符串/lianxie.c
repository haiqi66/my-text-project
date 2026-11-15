#include<stdio.h>
#include<string.h>
int mylen(const char *s){
    int count=0;
    int i = 0;
   while (s[i] != '\0')
   {i++;
    count ++;
   }
   return count;
}
int mycmp(const char *s1,const char *s2){
    int dex = 0;
    while (1)
    {if(s1[dex] != s2[dex]){
        break;
    }else if (s1[dex] == '\0' || s2[dex] == '\0'){
        break;
    }dex++;
    }return s1[dex] - s2[dex];
    
}
int main(int argc,char const *argv[]){
    
  // char line[]={"hello"};
  // printf("%lu\n",strlen(line));
  // printf("%lu",sizeof(line));
    char s1[]={"mv"};
    char s2[]={"mc"};
    printf("%d", strcmp(s1,s2));
    printf("%d",mycmp(s1,s2));
    return 0;
}
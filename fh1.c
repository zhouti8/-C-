#include<stdio.h>
int main(){
    int a=2;
    int b=2;
    int *p=0;
       p=&a;
     printf("a的值为%d地址为%p,p的值为%d,p的地址为%p",a,&a,*p,p);
     p=&b;
     b=*p+10;
     printf("修改后的p为%d",b);
     return 0;
    }

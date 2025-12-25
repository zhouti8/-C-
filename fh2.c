#include<stdio.h>
 int main(){
	 int A[5];
	 int *p=0;
         for(int i=0;i<5;i++){
    	printf("请输入第%d个整数\n",i+1);
        scanf("%d",&A[i]);
        }
         for(int i=0;i<5;i++){
         p=&A[i];
         printf("第%d个的值为%d,地址为%p\n",i+1,*p,p);
         }
       return 0;
 }       


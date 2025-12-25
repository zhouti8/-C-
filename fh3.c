#include<stdio.h>
 void swap(int *x, int *y){
	 int temp=*x;
	 *x=*y;
	 *y=temp;
	 printf("交换后的值为%d,%d",*x,*y);
 }
 int main(){
	 int a,b;
	 printf("请输入两个整数\n");
         scanf("%d%d",&a,&b);
	 swap(&a,&b);
	 return 0;
 }



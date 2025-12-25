#include<stdio.h>
#include"module.h"
 int main(){
	 int a=func1();
	 int b=func2();
	 printf("func1 is%d;func2 is%d;global_variable is%d",a,b,g_magic_number);
	 return 0;
 }

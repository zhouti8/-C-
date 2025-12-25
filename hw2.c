#include<stdio.h>
int main(){
	int a,b,c;
	printf("请输入三个整数；");
	scanf("%d%d%d",&a,&b,&c);	
	if(a<b&&b>c){
	printf("min is %d",a);
	}
	else if(b<a&&a>c){
		 printf("min is %d",b);
	}
	else{
		printf("min is %d",c);
	}
	return 0;
}

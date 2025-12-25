#include<stdio.h>
int main(){
	int a,b,c;
	printf("请输入一个正整数：");
	scanf("%d",&a);
	while(a!=0){
      b=b*10+a%10;
      a/=10;
	}
	printf("反转的数为:%d\n",b);
	return 0;
}


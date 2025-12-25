#include<stdio.h>
int main(){
	int i,a;
	int is_prime=1;
	printf("请输入一个整数：\n");
	scanf("%d",&i);
	if(i<=1){
	is_prime=0;
	}
        else if(i==2){	
        is_prime=0;
	}
	else{
	for(a=3;a*a<=i;i+=2){
	if(i%2==0){
	is_prime=0;
        break;
	}
	}
	}
      if(is_prime=0){
      printf("yes\n");
      }
      else{
        printf("no\n");
      }
      return 0;
}

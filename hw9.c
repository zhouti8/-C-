#include<stdio.h>
int main(){
	int n;
        printf("请输入一个奇数：");
	scanf("%d",&n);
        int b=(n+1)/2;
       for(int i=1;i<=n;i++){
       int c;
       if(i<=b){
	c=2*i-1;
       }
       else{
	c=2*(n-i)+1;
       }	
       int s=(n-c)/2;
       for(int j=0;j<s;j++){
	printf(" ");
       }
       for(int j=0;j<c;j++){
	       printf("*");
       }
       printf("\n");
       }
       return 0;
}

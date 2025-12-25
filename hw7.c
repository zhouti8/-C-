#include<stdio.h>
int main(){
	int a,i,c;
	int prime=0;
	printf("请输入一个较大的正数：");
	scanf("%d",&i);
      for(c=1;c<=i;c++){
	     if(c<=1){
        prime=0;
        }
        else if(c==2){
        prime=0;
        }
        else{
        for(a=3;a*a<=c;c+=2){
        if(c%2==0){
        prime=0;
        break;
        }
        }
        } 
      	if(prime=0){
	printf(".");
	}
        else{
	printf("%d\n",c);
	}
break;

      }
      return 0;
}


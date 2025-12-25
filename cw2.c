#include<stdio.h>
void count(int A[],int n){
	for(int i=0;i<n;i++){
	int num=1;
        if(A[i]==-1) continue;	
	for(int j=i+1;j<n;j++){
	if(A[i]==A[j]){
         num++;
 	 A[j]=-1;
	}
	}
	printf("该元素%d出现%d次\n",A[i],num);
	}
}
int main(){
  int size=10;
  int A[size];
  printf("请输入十个0-9的数字；\n");
  for(int a=0;a<size;a++){
  printf("请输入第%d个数字\n",a+1);
  scanf("%d",&A[a]);
   }
  count(A,size);
  return 0;
}

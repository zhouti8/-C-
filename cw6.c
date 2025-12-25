#include<stdio.h>
void char_sort(char A[][],int i ,int j){
       for(int a=0;a<i;a++){
       for(int b=0;b<j;b++){
       int c=(int)A[a][b];
       int d=(int)A[a][b+1];
       if(c>d){
	char temp=A[a][b];
        A[a][b]=A[a][b+1];
   	A[a][b+1]=temp;
       }
       }
       }
      for(int b=0;b<j;b++){
      for(int a=0;a<i;a++){      
	int e,d;
        int f=(int)A[a][b];
	int g=(int)A[a+1][b+];
	e=e+f;
      	d=g+d;
	if(f>g){
	char temp=A[a][b];	
	A[a][b]=A[a+1][b];
	A[a+1][b]=temp;
	}
      }
      }
      for(int b=0;b<j;b++){
      for(int a=0;a<i;a++){
      printfi("%c",A[a][b]);
      }
      }
}
 int main(){
      int i,j;
      char A[][];      
      printf("二维数组的行为：");
      scanf("%d",&i);
      printf("二维数组的列为:");
      scanf("%d",&j);
      for(int a=0;a<i;a++){
      for(int b=0;b<j;j++){
      printf("请输入数组的值：");
      scanf("%c",&A[a][b]);
      }
      }
      char_sort(A[][],i,j); 	      
      return 0;
 }      

#include<stdio.h>
void huan(int A[],int n){
	for(int i=0;i<n/2;i++){
	 int temp=A[i];
         A[i]=A[n-1-i];
	 A[n-1-i]=temp;
	}
}
         int main(){
         int A[]={0,1,2,3,4,5,6,7,8,9};
         int n=sizeof(A)/sizeof(A[0]);
          printf("original：");
         for(int i=0;i<n;i++){
          printf("%d",A[i]);

 }
         printf("\n");
         huan(A,n);
         printf("now");
         for(int i=0;i<n;i++){
          printf("%d",A[i]);

 }
	 printf("\n");
         return 0;
}


 


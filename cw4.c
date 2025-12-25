#include<stdio.h>
int main(){
	int A[2][3]={{1,2,3},{4,5,6,}};
	int i,j;
	for(i=0;i<2;i++){
	for(j=0;j<3;j++){
	printf("A[%d][%d]对应的内存镜像的值为：%d\n",i,j,A[i][j]);
	}
	}
	return 0;
}

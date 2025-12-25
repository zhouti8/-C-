#include<stdio.h>
int two_dim_array_access(int *x, int i, int j, int m ,int n,int C)
{
    int f1=i*C+j;
    int f2=m*C+n;
    int f3=f2-f1;
    return *(x+f3);
}
int main(){
	int A[2][3]={{1,2,3},{4,5,6}};
	int try1=two_dim_array_access(&A[0][0],0,0,1,2,3);
	printf("从A[0][0]访问A[1][2]的结果是：%d",try1);
	int try2=two_dim_array_access(&A[0][0],0,1,1,2,3);
        printf("从A[0][1]访问A[1][2]的结果是：%d",try2);
	if(try1==try2){
		printf("测试通过");
	}
	return 0;
}



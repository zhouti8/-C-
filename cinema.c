#include<stdio.h>
#define FILENAME "seats.dat"
int  seat[10][10];
void init_seat(){
	for(int i=0;i<10;i++){
		for(int j=0;j<10;j++){
			 seat[i][j]=0;
		}
	}
}
void print_seat(){
	printf("      当前座位情况      ");
	printf("        ");
	printf("\n");
	for(int j=0;j<10;j++){
		printf("%d",j+1);
	}
	printf("\n");
	for(int i=0;i<10;i++){
		printf("\n");
		printf("%d",i+1);
		
		for(int j=0;j<10;j++){
			if(seat[i][j]==0){
				printf("□");
			}
				else{
					printf("■");

		}
	}
}
}
void up_seat(){
	FILE *file=fopen(FILENAME,"wb");
	if(file==NULL){
		printf("false");
		return;
	}
	fwrite(seat,sizeof(int),10*10,file);
	fclose(file);
}
void down_seat(){
	FILE *file=fopen(FILENAME,"rb");
	if(file==NULL){
		printf("no file,initialize");
		init_seat();
		return;
	}
		fread(seat,sizeof(int),10*10,file);
		fclose(file);
	
}
void select_seat(){
	 int i,j;
	 printf("请选座您座位的行和列");
	 scanf("%d%d",&i,&j);
	 i--;
	 j--;
	 if(seat[i][j]==1){
		 printf("该座位已被售出\n");
	 }
		 else{
			 seat[i][j]=1;
			 up_seat();
		 }
	 }

int main(){
        down_seat();
	printf("按1购座\n");
	printf("按0退出购座\n");
        int choice=0;
	do{
		printf("请输入你的操作\n");
		scanf("%d",&choice);
		switch(choice){
			case 1:
				print_seat();
				printf("\n");
                                select_seat();
		}
	}while(choice!=0);
	return 0;
}

                      
	



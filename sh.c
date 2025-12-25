#include<stdio.h>
struct Student{
	char name[50];
	int score;
        int id;
};typedef struct Student Student;
Student students[150];
int count=0;
void inputStudent(){
        Student s;
	printf("id is\n");
	scanf("%d",&s.id);
	printf("name is\n");
	scanf("%s",s.name);
	printf("score is\n");
	scanf("%d",&s.score);
        students[count]=s;
	count++;
	}
void search(){
	int a=0;
	printf("id is");
	scanf("%d",&a);
	for(int i=0;i<count;i++){
		if(students[i].id==a){
			
			printf("id is%d\n",students[i].id);
			printf("name is%s\n",students[i].name);
			printf("score is%d\n",students[i].score);
		}
	}
}
void sort(){
	int i,j;
	int a=1;
	for(i=0;i<count;i++){
		for(j=0;j<count;j++){
			if(students[j].score<students[i].score){
	                     int  temp;
				temp=students[j].score;
				students[j].score=students[i].score;
				students[i].score=temp;
			}
		}
	}
	for(i=0;i<count;i++){
		printf("%d. name:%s id:%d score:%d\n",a,students[i].name,students[i].id,students[i].score);
		a++;
	}
}
void statistics(){
	int a=0;
	int b=0;
	int c=0;
	for(int i=0;i<count;i++){
		if(students[i].score>=80&&students[i].score<=100){
			a++;
			printf("Score A:");
			printf("%s %d\n",students[i].name,students[i].score);
		}
		else if(students[i].score>=60&&students[i].score<80){
			b++;
			printf("Score B:");
			printf("%s %d\n",students[i].name,students[i].score);
		}
		else{
			c++;
			printf("Score C:");
			printf("%s,%d\n",students[i].name,students[i].score);

		}
	}
	printf("The number of A is%d,B is%d,C is%d\n",a,b,c);
}
int main(){
	int choice;
	do{
		printf("扣0退出系统\n");
	        printf("扣1输入学生数据\n");
	        printf("扣2查询学生数据\n");
         	printf("扣3对学生成绩排序\n");
        	printf("扣4统计学生数据\n");
        	scanf("%d",&choice);
		switch(choice){
			case 1:inputStudent(); break;
			case 2:search();break;
			case 3:sort();break;
			case 4:statistics();break;
                        case 0:printf("退出系统");break;
		}
	}	while(choice!=0);
		return 0;
	}
			              

        

        
		










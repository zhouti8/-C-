#include<stdio.h>
 struct Student{
	 char name[20];
	 int score;
 };
typedef struct Student Student;
  void inputStudent(Student *s){
	  printf("请输入学生姓名\n");
	  scanf("%19s",s->name);
	  printf("请输入score\n");
	  scanf("%d",&(s->score));
  }
int main(){
	Student student[3];
	for(int i=0;i<3;i++){
	printf("请输入第%d个学生数据",i+1);
        inputStudent(&student[i]);
        }
        for(int i=0;i<3;i++){
        Student *s=&student[i];
        printf("name:%s,score:%d\n",s->name,s->score);
        }
	Student *Max=student;
        for(int i=0;i<3;i++){
        if(student[i].score>Max->score){
	Max=&student[i];
        }	
	}
	printf("最高成绩同学是%s,成绩为%d",Max->name,Max->score);
	return 0;
}



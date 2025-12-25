#include<stdio.h>

int isLeapYear(int year){

        return(year%4==0&&year%100!=0)||(year%400==0);

}

int main(){

  int year=0;
  int month=0;

  int a=0;

  int d=0;//闰年数        

  printf("please input year:\n");

  printf("please input month:\n");

  scanf("%d%d",&year,&month);

  for(int oyear=1;oyear<year;oyear++){

          if(isLeapYear(oyear)){

          d++;}

  }

  a=(year-d-1)*365+d*366;

 if(isLeapYear(year)){

         if(month==1){

          a=a+0;}

 else if(month==2){

          a=a+31;}

 else if(month==3){

          a=a+60;}

else if(month==4){

          a=a+91;}

else if(month==5){

          a=a+121;}

else if(month==6){

          a=a+152;}

else if(month==7){

          a=a+182;}

else if(month==8){

          a=a+213;}

else if(month==9){

          a=a+244;}

else if(month==10){

          a=a+274;}

else if(month==11){

          a=a+305;

}

else {

          a=a+335;}

 }

else{

         if(month==1){

          a=a+0;}

 else if(month==2){

          a=a+31;}

 else if(month==3){

          a=a+59;}

else if(month==4){

          a=a+90;}

else if(month==5){

          a=a+120;}

else if(month==6){

          a=a+151;}

else if(month==7){

          a=a+181;}

else if(month==8){

          a=a+212;}

else if(month==9){

          a=a+243;}

else if(month==10){

          a=a+273;}

else if(month==11){

          a=a+304;

}

else {

          a=a+334;}

 }
int i=0;//max
if(isLeapYear(year)){

         if(month==1){

          i=30;}

 else if(month==2){

          i=29;}

 else if(month==3){

          i=31;}

else if(month==4){

          i=30;}

else if(month==5){

          i=31;}

else if(month==6){

          i=30;}

else if(month==7){

          i=31;}

else if(month==8){

          i=31;}

else if(month==9){

          i=30;}

else if(month==10){

          i=31;}

else if(month==11){

          i=30;

}

else {

          i=31;}

 }

else{

         if(month==1){

          i=30;}

 else if(month==2){

          i=28;}

 else if(month==3){

          i=31;}

else if(month==4){

          i=30;}

else if(month==5){

          i=31;}

else if(month==6){

          i=30;}

else if(month==7){

          i=31;}

else if(month==8){

          i=31;}

else if(month==9){

          i=30;}

else if(month==10){

          i=31;}

else if(month==11){

          i=30;

}

else {

          i=31;}
	  }
 int m=739567;//2025年11月12日的总天数
 int weekday=0;	      
for(int day=1;day<=i;day++){
 int h=1;
 a=a+h; 
 if(a>m){
 int n=(a-m)%7;
  weekday=(n+3)%7;
 }
 else if(a<m){
 int n=(m-a)%7;
  weekday=(3-n+7)%7;}
 else{
 printf("2025年11月12日是星期三\n");
 }
char* weekdays[]={"日","一","二","三","四","五","六"};
printf("%d年%d月%d日是星期%s\n",year,month,day,weekdays[weekday]);
}

return 0;
}



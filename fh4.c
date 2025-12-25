#include<stdio.h>
 int my_strlen(char*str){
	 const char*ptr=str;
	 while(*ptr!='\0'){
	     ptr++;
	 }
	 return ptr-str;
 }
 int main(){
   char str[]="Hello,world!";
   printf("字符串为%s\n",str);
   printf("字符串的长度为:%d",my_strlen(str));
   return 0;
 }   

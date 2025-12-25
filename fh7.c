#include<stdio.h>
typedef struct list_item{
	int data;
	struct list_item *next;
} list_item;
  void erase_list(list_item *next;){
	 list_item *current=head;
	 list_item *next_node;
	 while(current!=NULL){
         next_node=current->next;
	 free(current);
	 current=next_node;}
  }

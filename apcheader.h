#ifndef header_h
#define header_h
#endif
#include <stdio.h>
#include <string.h>

typedef struct doublelist
{
    struct doublelist *prev;
    struct doublelist *next;
    int data;
}dlist;
int listlength(dlist **head);
int listcmp(dlist **head_1,dlist **head2);
void delete(dlist **head,dlist **tail);
void add_to_list(char *argv[],dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,int *flag,int *option);
int validate(int argc,char *argv[]);
void printlist(dlist **head);
void delete_first(dlist **head,dlist **tail);
void doublelist_addlast(dlist **head,dlist **tail,int data);
void doublelist_addfirst(dlist **head,dlist **tail,int data);
dlist *addition(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail);
dlist *substraction(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail);
dlist *multiplication(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail);
dlist *division(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail);




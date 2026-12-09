#include "apcheader.h"
#include<stdio.h>
int main(int argc,char *argv[])
{
    int flag;
    int option;
    int ret;
    dlist *num1_head=NULL,*num2_head=NULL,*num1_tail=NULL,*num2_tail=NULL,*result_head=NULL,*result_tail=NULL;
    ret=validate(argc,argv);
    if(ret==-1)
    {
        printf("INPUT IS WRONG");
        return 0;
    }
    else
    {
        add_to_list(argv,&num1_head,&num1_tail,&num2_head,&num2_tail,&flag,&option);
    }
    switch(option)
    {
        case '+':
        addition(&num1_head,&num1_tail,&num2_head,&num2_tail,&result_head,&result_tail);
        if(flag==-1)
        {
            result_head->data=result_head->data*-1;
        }
        printlist(&result_head);
        break;
        case '-':substraction(&num1_head,&num1_tail,&num2_head,&num2_tail,&result_head,&result_tail);
        if(flag==-1)
        {
            result_head->data=result_head->data*-1;
        }
        printlist(&result_head);
        break;
        case '*':multiplication(&num1_head,&num1_tail,&num2_head,&num2_tail,&result_head,&result_tail);
        if(flag==-1)
        {
            result_head->data=result_head->data*-1;
        }
        printlist(&result_head);
        break;
        case '/':division(&num1_head,&num1_tail,&num2_head,&num2_tail,&result_head,&result_tail);
        if(result_head->data!=0)
        {
            if(flag==-1)
        {
            result_head->data=result_head->data*-1;
        }
        }
        printlist(&result_head);
        break;
        default:printf("exiting..");
    }

}
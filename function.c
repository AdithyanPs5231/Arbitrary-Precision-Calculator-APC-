#include "apcheader.h"
#include<stdio.h>
#include<stdlib.h>
//to take length of two link lists to compare 
int listlength(dlist **head)
{
    int count=0;
    dlist *temp=*head;
    while(temp!=NULL)
    {
        temp=temp->next;
        count++;
    }
    return count;
}

//to compare the number stored in two link lists  
int listcmp(dlist **head_1,dlist **head_2)
{
    if(listlength(head_1)>listlength(head_2))
    {
        return 1;
    }
    else if(listlength(head_1)<listlength(head_2))
    {
        return -1;
    }
    else
    {
    int diff;
    dlist *temp1=*head_1,*temp2=*head_2;
    while(temp1!=NULL && temp2!=NULL)
    {
        diff=temp1->data-temp2->data;
        if(diff!=0)
        {
            return diff;
        }
        temp1=temp1->next;
        temp2=temp2->next;
    }
    return 0;
    }
}

//to delete all elements stored in a link list 
void delete(dlist **head,dlist ** tail)
{
    dlist *prev;
    dlist *temp=*tail;
    while(temp!=NULL)
    {
        prev=temp;
        temp=temp->prev;
        free(prev);
    }
    *head=NULL;
    *tail=NULL;
}

//delete first element in a link list
void delete_first(dlist **head,dlist **tail)
{
    dlist *temp;
    if(*head==NULL)
    {
        return;
    }
    if((*head)==(*tail))
    {
        free(*head);
        *head=NULL;
        *tail=NULL;
        return;
    }
    temp=*head;
    *head=(*head)->next;
    (*head)->prev=NULL;
    return;
    
}

//for validating the input 
//it validates the characters are numbers or arithmatic operations if not return failure
int validate(int argc,char *argv[])
{
    int i;
    if(argc!=4)
    {
        return -1;
    }
    for(i=0;argv[1][i]!='\0';i++)
    {
        if(!(argv[1][i]>=48 && argv[1][i]<=57 || argv[1][i]=='-') )
        {
           if(argv[1][0]!='-' && argv[1][0]!='+')
            {
            return -1;
            }
        }
    }
    for(i=0;argv[3][i]!='\0';i++)
    {
        if(!(argv[3][i]>=48 && argv[3][i]<=57 ))
        {
            if(argv[3][0]!='-' && argv[3][0]!='+')
            {
            return -1;
            }
        }
    }
    if(argv[2][0]!='+' && argv[2][0]!='-' && argv[2][0]!='x' && argv[2][0]!='/')
    {
        return -1;
    }
    return 0;
}

// to adding the last element
void doublelist_addlast(dlist **head,dlist **tail,int data)
{
    dlist *new;
    new=malloc(sizeof(dlist));
    new->data=data;
    new->next=NULL;
    new->prev=*tail;
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return;
    }
    (*tail)->next=new;
    *tail=new;
    return;
}
//to adding the first element
void doublelist_addfirst(dlist **head,dlist **tail,int data)
{
    dlist *new;
    new=malloc(sizeof(dlist));
    new->data=data;
    new->next=*head;
    new->prev=NULL;
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return;
    }
    (*head)->prev=new;
    *head=new;
    return;
}
//to load the strings into link list one by one
//it also set the option to decide which operation to do and flag to change the sign 
void add_to_list(char *argv[],dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,int *flag,int *option)
{
    int i;
    for(i=0;argv[1][i]!='\0';i++)
    {
        doublelist_addlast(num1_head,num1_tail,argv[1][i]-'0');
    }
    for(i=0;argv[3][i]!='\0';i++)
    {
        doublelist_addlast(num2_head,num2_tail,argv[3][i]-'0');
    }
    if((*num1_head)->data=='+'-'0')
    {
        delete_first(num1_head,num1_tail);
    }
    if((*num2_head)->data=='+'-'0')
    {
        delete_first(num2_head,num2_tail);
    }
    if(argv[2][0]=='+')
    {
        if((*num2_head)->data=='-'-'0' && (*num1_head)->data=='-'-'0')
        {
            *option='+';
            *flag=-1;
            delete_first(num1_head,num1_tail);
            delete_first(num2_head,num2_tail);
        }
        else if((*num2_head)->data=='-'-'0')
        {
            *option='-';
            *flag=0;
            delete_first(num2_head,num2_tail);
        }
        else if((*num1_head)->data=='-'-'0')
        {
            *option='-';
            *flag=0;
            delete_first(num1_head,num1_tail);
        }
        else
        {
            *option='+';
            *flag=+1;
        }

        
    }
    else if(argv[2][0]=='-')
    {
        if((*num2_head)->data=='-'-'0' && (*num1_head)->data=='-'-'0')
        {
            *option='-';
            *flag=-1;
            delete_first(num1_head,num1_tail);
            delete_first(num2_head,num2_tail);
        }
        else if((*num2_head)->data=='-'-'0')
        {
            *option='+';
            *flag=+1;
            delete_first(num2_head,num2_tail);
        }
        else if((*num1_head)->data=='-'-'0')
        {
            *option='+';
            *flag=-1;
            delete_first(num1_head,num1_tail);
        }
        else
        {
            *option='-';
            *flag=0;
        }
        
        
    }
    else if(argv[2][0]=='x')
    {
        if((*num2_head)->data=='-'-'0' && (*num1_head)->data=='-'-'0')
        {
            *option='*';
            *flag=0;
            delete_first(num1_head,num1_tail);
            delete_first(num2_head,num2_tail);
        }
        else if((*num2_head)->data=='-'-'0')
        {
            *option='*';
            *flag=-1;
            delete_first(num2_head,num2_tail);
        }
        else if((*num1_head)->data=='-'-'0')
        {
            *option='*';
            *flag=-1;
            delete_first(num1_head,num1_tail);
        }
        else
        {
            *option='*';
            *flag=0;
        }
        
        
    }
    else if(argv[2][0]=='/')
    {
        if((*num2_head)->data==0)
        {
            printf("\ndivision by zero gives infinity..");
            *option='2';
            return;
        } 
        if((*num2_head)->data=='-'-'0' && (*num1_head)->data=='-'-'0')
        {
            *option='/';
            *flag=0;
            delete_first(num1_head,num1_tail);
            delete_first(num2_head,num2_tail);
        }
        else if((*num2_head)->data=='-'-'0')
        {
            *option='/';
            *flag=-1;
            delete_first(num2_head,num2_tail);
        }
        else if((*num1_head)->data=='-'-'0')
        {
            *option='/';
            *flag=-1;
            delete_first(num1_head,num1_tail);
        }
        else
        {
            *option='/';
            *flag=0;
        }
        
        
    }
    return;

}

//to print the link list
void printlist(dlist **head)
{
    int flag=0;
    dlist *temp;
    temp=*head;
    while(temp!=NULL)
    {
        printf("%d",temp->data);
        temp=temp->next;
    }
    printf("\n");
}



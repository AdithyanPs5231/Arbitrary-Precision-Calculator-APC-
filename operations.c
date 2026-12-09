#include "apcheader.h"
#include<stdio.h>
#include<stdlib.h>

dlist *addition(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail)
{
    int carry=0,sum;
    dlist *temp_1,*temp_2;
    temp_1=*num1_tail;
    temp_2=*num2_tail;
    while(temp_2!=NULL && temp_1!=NULL)
    {
        //taking carry 1 if the sum exceeds 10 and adds that with the next number doing till
        //any of the link list is empty  
        sum=temp_1->data+temp_2->data+carry;
        carry=0;
        if(sum>9)
        {
            carry=1;
            doublelist_addfirst(result_head,result_tail,sum%10);
        }
        else
        {
            doublelist_addfirst(result_head,result_tail,sum);
        }
        temp_1=temp_1->prev;
        temp_2=temp_2->prev;
    }
    while(temp_1!=NULL || temp_2!=NULL)
    {
        //adding the other link list elements into result link list after one link list is compelted
        if(temp_2==NULL)
        {
        doublelist_addfirst(result_head,result_tail,temp_1->data+carry);
        temp_1=temp_1->prev;
        carry=0;
        }
        else
        {
            doublelist_addfirst(result_head,result_tail,temp_2->data+carry);
        temp_2=temp_2->prev;
        carry=0;
        }
    }
    if(carry==1)
    {
        doublelist_addfirst(result_head,result_tail,1);
    }
    while((*result_head)->next!=NULL && (*result_head)->data==0)
    {
        delete_first(result_head,result_tail);
    }
    return *result_head;

    
}

dlist *substraction(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail)
{
    int sum;
    int carry=0;
    dlist *temp;
    int flag=0;
    //checking which number is greater and doing the substraction according to it
    if(listcmp(num1_head,num2_head)<0)
    {

        flag=1;
        dlist *temp_1=*num2_tail,*temp_2=*num1_tail;
    while(temp_2!=NULL && temp_1!=NULL)
    {
        //here if the number of the num1 is less we are borrowing one number from the 
        //next number and adding 10 t it and doing substraction and adding to the link list
        if(temp_1->data < temp_2->data)
        {
            sum=(temp_1->data+10)-temp_2->data;
            (temp_1->prev)->data=(temp_1->prev)->data-1;
        }
        else
        {
            sum=temp_1->data-temp_2->data;
        }
        doublelist_addfirst(result_head,result_tail,sum);
        temp_1=temp_1->prev;
        temp_2=temp_2->prev;
    }
    while(temp_1!=NULL || temp_2!=NULL)
    {
        if(temp_1==NULL)
        {
        if(temp_2->data<0)
        {
            temp_2->data=temp_2->data+10;
            (temp_2->prev)->data=(temp_2->prev)->data-1;
        }
        doublelist_addfirst(result_head,result_tail,temp_2->data);
        temp_2=temp_2->prev;
        }
        else
        {
           if(temp_1->data<0)
        {
            temp_1->data=temp_1->data+10;
            (temp_1->prev)->data=(temp_1->prev)->data-1;
        }
        doublelist_addfirst(result_head,result_tail,temp_1->data);
        temp_1=temp_1->prev;
        }
    }
    temp=*result_head;
    while(temp->data==0 && temp->next!=NULL)
    {
        delete_first(result_head,result_tail);
        temp=temp->next;
    }
    if(flag==1)
    {
        (*result_head)->data=(*result_head)->data * -1;
    }
    return *result_head;
    }
    else
    {
    dlist *temp_1=*num1_tail,*temp_2=*num2_tail;
    while(temp_2!=NULL && temp_1!=NULL)
    {
        if(temp_1->data < temp_2->data)
        {
            sum=(temp_1->data+10)-temp_2->data;
            (temp_1->prev)->data=(temp_1->prev)->data-1;
        }
        else
        {
            sum=temp_1->data-temp_2->data;
        }
        doublelist_addfirst(result_head,result_tail,sum);
        temp_1=temp_1->prev;
        temp_2=temp_2->prev;
    }
    while(temp_1!=NULL || temp_2!=NULL)
    {
        if(temp_1==NULL)
        {
        if(temp_2->data<0)
        {
            temp_2->data=temp_2->data+10;
            (temp_2->prev)->data=(temp_2->prev)->data-1;
        }
        doublelist_addfirst(result_head,result_tail,temp_2->data);
        temp_2=temp_2->prev;
        }
        else
        {
           if(temp_1->data<0)
        {
            temp_1->data=temp_1->data+10;
            (temp_1->prev)->data=(temp_1->prev)->data-1;
        }
        doublelist_addfirst(result_head,result_tail,temp_1->data);
        temp_1=temp_1->prev;
        }
    }
    if(flag==1)
    {
        (*result_head)->data=(*result_head)->data * -1;
    }
    temp=*result_head;
    while(temp->data==0 && temp->next!=NULL)
    {
        delete_first(result_head,result_tail);
        temp=temp->next;
    }
    while((*result_head)->next!=NULL && (*result_head)->data==0)
    {
        delete_first(result_head,result_tail);
    }
    return *result_head;
    }
}


dlist *multiplication(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail)
{
    int carry=0,sum,count=1,i;
    dlist *r3_head=NULL,*r3_tail=NULL,*r2_head=NULL,*r2_tail=NULL;
    dlist *temp_1=*num1_tail,*temp_2=*num2_tail;
    //taking each number from one link list and multiplying it with the whle seconf link list and storing it in another link list
    //here also we are adding the reminder of 10 of the product into the link link list and division of 10 is added with the next product
    //for the first element it is adding into result and after that it is adding into r2 link list
    while(temp_2!=NULL)
    {
        temp_1=*num1_tail;
        if(temp_2->next==NULL)
        {
            while(temp_1!=NULL)
            {
                sum=temp_1->data*temp_2->data;
                sum=sum+carry;
                carry=0;
                if(sum>9)
                {
                    carry=sum/10;
                    sum=sum%10;
                }
                doublelist_addfirst(result_head,result_tail,sum);
                temp_1=temp_1->prev;
            }
            if(carry>0)
            {
                doublelist_addfirst(result_head,result_tail,carry);
                carry=0;
            }
            temp_2=temp_2->prev;

        }
        //after completely adding the r2,r2 and result is added t get r3 and r3 is loaded into result
        else
        {
            for(i=0;i<count;i++)
            {
                doublelist_addfirst(&r2_head,&r2_tail,0);
            }
            count++;
            while(temp_1!=NULL)
            {
                sum=temp_1->data*temp_2->data;
                sum=sum+carry;
                carry=0;
                if(sum>9)
                {
                    carry=sum/10;
                    sum=sum%10;
                }
                doublelist_addfirst(&r2_head,&r2_tail,sum);
                temp_1=temp_1->prev;
            }
            if(carry>0)
            {
                doublelist_addfirst(&r2_head,&r2_tail,carry);
                carry=0;
            }
            delete(&r3_head,&r3_tail);
            addition(result_head,result_tail,&r2_head,&r2_tail,&r3_head,&r3_tail);
            delete(&r2_head,&r2_tail);
            delete(result_head,result_tail);
            addition(&r2_head,&r2_tail,&r3_head,&r3_tail,result_head,result_tail);
            temp_2=temp_2->prev;

        }

    }
    //if there is any leading zero it removing by deleting
    while((*result_head)->next!=NULL && (*result_head)->data==0)
    {
        delete_first(result_head,result_tail);
    }
    return *result_head;

}

dlist *division(dlist **num1_head,dlist **num1_tail,dlist **num2_head,dlist **num2_tail,dlist **result_head,dlist **result_tail)
{
    //comparing the link lists to find which is greater
    // if num2 is greater the output will be zero
    if(listcmp(num1_head,num2_head)<0)
    {
        doublelist_addfirst(result_head,result_tail,0);
        return *result_head;
    }
    // if num2 is just 1 the output will be num1
    if((*num2_head)->next==NULL && (*num2_head)->data==1)
    {
        *result_head=*num1_head;
        *result_tail=*num1_tail;
        return *num1_head;
    }
    dlist *temp=*num1_head;
    dlist *zero_head=NULL,*zero_tail=NULL;
    dlist *multiply_head=NULL,*multiply_tail=NULL;
    dlist *div1_head=NULL,*div1_tail=NULL;
    dlist *div2_head=NULL,*div2_tail=NULL;
    dlist *out_head=NULL,*out_tail=NULL;
    dlist *prev_head=NULL,*prev_tail=NULL;
    dlist *rem_head=NULL,*rem_tail=NULL;
    dlist *reserve_head=NULL,*reserve_tail=NULL;
    int count=1;
    //first taking one element from num1 and checking is it divisible by multiples of num2 
    // at the time the out becomes negative the previous multiple of num2 is substracted from num1
    //anfd the previus multiplier is added to result 
    // if the substraction is not happening for first multiple of num2 then we are adding nee mre value from num1 to substract
    // repeating this till the num1 completes
    while(temp!=NULL)
    {
        count=1;
        delete(&div2_head,&div2_tail);
        addition(num2_head,num2_tail,&zero_head,&zero_tail,&div2_head,&div2_tail);
        doublelist_addlast(&div1_head,&div1_tail,temp->data);
        delete(&reserve_head,&reserve_tail);
        //reserve link list is created to store the div to preserve that value
        addition(&div1_head,&div1_tail,&zero_head,&zero_tail,&reserve_head,&reserve_tail);
        delete(&multiply_head,&multiply_tail);
        doublelist_addfirst(&multiply_head,&multiply_tail,count);
        delete(&prev_head,&prev_tail);
        while(out_head==NULL || out_head->data>=0)
        {
        delete(&out_head,&out_tail);
        delete(&prev_head,&prev_tail);
        //previous multiplier is loaded to prev
        addition(&div2_head,&div2_tail,&zero_head,&zero_tail,&prev_head,&prev_tail);
        delete(&div2_head,&div2_tail);
        //new multiplier is created by dividing the num2 with the incremented value
        multiplication(num2_head,num2_tail,&multiply_head,&multiply_tail,&div2_head,&div2_tail);
        //substraction and storing in out 
        substraction(&div1_head,&div1_tail,&div2_head,&div2_tail,&out_head,&out_tail);
        delete(&div1_head,&div1_tail);
        //div_1 is restored because of changing while substracting
        addition(&reserve_head,&reserve_tail,&zero_head,&zero_tail,&div1_head,&div1_tail);
        count++;
        delete(&multiply_head,&multiply_tail);
        doublelist_addlast(&multiply_head,&multiply_tail,count);
        }
        //if first substrcations  is -ve and nothing is added to result we are just incrementing the temp into next value t take the value
        if(count==2 && *result_head==NULL)
        {
            temp=temp->next;
            delete(&out_head,&out_tail);
            if(div1_head->data==0)
        {
            div1_head=NULL;
            div1_tail=NULL;
        }
        }
        //if result is not empty and first substraction is -ve increment temp and add 0 to result
        else if(count==2)
        {
            temp=temp->next;
            delete(&out_head,&out_tail);
            doublelist_addlast(result_head,result_tail,0);
            if(div1_head->data==0)
        {
            div1_head=NULL;
            div1_tail=NULL;
        }
        }
        //if the not first multiple substraction is -ve prev  mulyiplier is added to result
        //and prev multple is substracted from the number and temp is incremented to add the next number 
        else
        {
        substraction(&div1_head,&div1_tail,&prev_head,&prev_tail,&rem_head,&rem_tail);
        delete(&div1_head,&div1_tail);
        addition(&rem_head,&rem_tail,&zero_head,&zero_tail,&div1_head,&div1_tail);
        delete(&rem_head,&rem_tail);
        doublelist_addlast(result_head,result_tail,count-2);
        temp=temp->next;
        delete(&out_head,&out_tail);
        if(div1_head->data==0)
        {
            div1_head=NULL;
            div1_tail=NULL;
        }
        }
    }
    while((*result_head)->next!=NULL && (*result_head)->data==0)
    {
        delete_first(result_head,result_tail);
    }
    return *result_head; 
}
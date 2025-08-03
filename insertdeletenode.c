#include "inverted_search.h"

int insert_at_last(Slist **head, char *str)
{
    Slist *new=malloc(sizeof(Slist));
    
    if(new==NULL)
    {
         return FAILURE;
    }
    
    strcpy(new->filename,str);
    new->link=NULL;
    //printf("%p\n",head->data);
    
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    else
    {
        Slist *temp=*head;
        while(temp->link != NULL)
        {
            temp=temp->link;
        }
        temp->link=new;
        return SUCCESS;
    }
    
}

void print_list(Slist *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (head)		
	    {
		    printf("%s -> ", head -> filename);
		    head = head -> link;
	    }

	    printf("NULL\n");
    }
}

int sl_delete_element(Slist **head, char *str)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    
	Slist *temp=*head;
    Slist *prev=*head;
    if((*head)->link==NULL) // IT FINDS WHETER THE LIST HAS ONLY ONE ELEMENT
    {   
        
        if(strcmp((*head)->filename,str)==0) // CHECKS FOR THE DATA EQUISATION
        {
            free(*head);    //freeing of address
             *head=NULL;       //pointing header to the null
        
        return SUCCESS;
        }
        else
            return FAILURE;  //IF THE DATA IS NOT EQUALL IT WOULD RETURN FAILURE
    }
    
        if(strcmp((temp)->filename,str)==0)  //CHCKING WHETEHR DATA GETS EQULA TO THE DATA GIVEN
        {
            *head=temp->link;   //UPDATAING THE prev NODE  LINK WITH TEMP LINK
            free(temp);                //freeing of  ADDRESS
            return SUCCESS;
        }
    
    while(temp!=NULL)           //TRANSVERS UPTO THE LAST NODE
    {   
        if(strcmp((temp)->filename,str)==0)  //CHCKING WHETEHR DATA GETS EQULA TO THE DATA GIVEN
        {
            prev->link=temp->link;   //UPDATAING THE prev NODE  LINK WITH TEMP LINK
            free(temp);                //freeing of  ADDRESS
            return SUCCESS;
        }
        prev=temp;
        temp=temp->link;
    }
    return FAILURE;
    
}
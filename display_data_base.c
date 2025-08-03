#include "inverted_search.h"

int display_data_base(Slist **head, hash_t *hashalpha)
{   
    int flag=1;
    for(int i=0;i<27;i++)
    {   
        if(hashalpha[i].link!=NULL)
        {   flag=0;
            main_node *mpointer=hashalpha[i].link;
            printf("string          filecount          file        wordcount\n");
            while(mpointer)
            {
                printf("\n %.30s       %d  ",mpointer->word, mpointer->file_count);
                if(mpointer->sublink!=NULL)
                {
                    sub_node *spointer=mpointer->sublink;
                    while(spointer)
                    {
                        printf("    %.30s     %d   ",spointer->filename,spointer->wordcount);
                        spointer=spointer->link;
                    }
                }
                mpointer=mpointer->mainlink;
            }
        }
    }
    if(flag)
    {
        printf("INFO : The database is empty, choose create data base or update data base to upload data base\n");
    }
}
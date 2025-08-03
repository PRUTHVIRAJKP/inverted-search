#include "inverted_search.h"

int main(int argc, char *argv[])
{
    Slist *head = NULL;
    for (int i = 1; i < argc; i++)
    {
        if (strcasestr(argv[i], ".txt") == NULL)
        {
            printf("%s is not of .txt file extension, so cant be added to data base\n", argv[i]);
            continue;
        }
        FILE *fp;
        if ((fp = fopen(argv[i], "r")) == NULL)
        {
            printf("%s file is not opening, so cant be added to the database\n", argv[i]);
            continue;
        }
        fseek(fp, 0, SEEK_END);
        if (ftell(fp) == 0)
        {
            printf("%s file is empty wiithout any content, so cant be added to the data base\n", argv[i]);
            continue;
        }
        Slist *temp = head;
        int flag = 0;
        while (temp)
        {
            if (strcmp(temp->filename, argv[i]) == 0)
            {
                printf("the %s file is already existed, so its not added again\n", argv[i]);
                flag = 1;
                break;
            }
            temp = temp->link;
        }
        if (flag)
        {
            continue;
        }
        if (insert_at_last(&head, argv[i]) == FAILURE)
        {
            printf("%s file is not inserted in linked list, even thougha all the conditions are matching\n", argv[i]);
        }
    }
    
    hash_t hashalpha[27];
    createhash(hashalpha, 27);
            int updateflag = 0;
        int createflag = 0;
    while (1)
    {
        print_list(head);
        int choice;
        printf("\nSelect your choice among following options:\n 1. Create DATABASE\n 2. Display DATABASE\n 3. Update DATABASE\n 4. Search\n 5. Save Database\n 6. Exit\n ENTER YOUR CHOICE\n");
        scanf("%d", &choice);
        int prgflag = 0;
        switch (choice)
        {
        case 1:
            if (createflag == 0)
            {
                if(head==NULL)
                {
                    printf("INFO : file list is empty, create database is not possible\n");
                }
                else{
                create_data_base(&head, hashalpha);
                createflag = 1;
                }
            }
            else
            {
                printf("INFO : Create data base has been already performed\n");
            }
            /* code */

            break;
        case 2:

            display_data_base(&head, hashalpha);
            break;
        case 4:
            search_data_base(&head, hashalpha);
            break;
        case 5:
            save_data_base(&head, hashalpha);
            break;
        case 3:
            if (updateflag == 0)
            {
                if (createflag == 0)
                {
                    update_data_base(&head, hashalpha);
                    updateflag = 1;
                }
                else
                {
                    printf("INFO : once the data base is created, update database operation is not valid\n");
                }
            }
            else
            {
                printf("INFO : Data base is already up to date, once update data base done, again update data base is not possible\n");
            }
            break;
        case 6:
            prgflag = 1;
            break;
        default:
            printf("\nINFO : Enter a valid option\n");
            break;
        }
        if (prgflag)
        {
            printf("INFO : EXIT FROM THE PROGRAM\n");
            break;
        }
    }
}
#include "inverted_search.h"

int update_data_base(Slist **head, hash_t *hashalpha)
{
    char database[30];
    printf("\nEnter the Data Base file with .txt extenstion\n");
    scanf("%s", database);
    if (strstr(database, ".txt"))
    {

        FILE *fp;
        if ((fp = fopen(database, "r")) == NULL)
        {
            printf("The database file is not opening\n");
            return FAILURE;
        }
        char fch = fgetc(fp);
        fseek(fp, -2, SEEK_END);
        char lch = fgetc(fp);
        if (fch != '#' )
        {
            printf("The database file is not valid\n");
            return FAILURE;
        }
        fseek(fp, 0, SEEK_SET);
        char ch;
        while ((ch = fgetc(fp)) == '#')
        {
            char inde[10], word[30], filecount[10];
            fscanf(fp, "%[^;];", inde);
            fscanf(fp, "%[^;];", word);
            printf("%s  ",word);
            fscanf(fp, "%[^;];", filecount);

            int ind = atoi(inde);
            int filecon = atoi(filecount);

            if (hashalpha[ind].link == NULL)
            {
                main_node *mptr = malloc(sizeof(main_node));
                mptr->file_count = filecon;
                strcpy(mptr->word, word);
                mptr->mainlink = NULL;
                sub_node *prev;
                for (int i = 1; i <= filecon; i++)
                {
                    char wordcount[10], filename[30];

                    fscanf(fp, "%[^;];", wordcount);
                    fscanf(fp, "%[^;];", filename);
                    sl_delete_element(head, filename);

                    int wordcon = atoi(wordcount);

                    sub_node *sptr = malloc(sizeof(sub_node));

                    sptr->wordcount = wordcon;
                    strcpy(sptr->filename,filename);
                    sptr->link = NULL;

                    if (i == 1)
                    {
                        mptr->sublink = sptr;
                    }
                    else
                    {
                        prev->link = sptr;
                    }
                    prev = sptr;
                }
                hashalpha[ind].link = mptr;
                char waste;
                while ((waste = fgetc(fp)) != '\n')
                {
                    if (ch == EOF)
                    {
                        printf("End of file is recevied\n");
                        return 0;
                    }
                }
                continue;
            }
            else
            {
                main_node *mpointer = hashalpha[ind].link;
                main_node *mainprev = hashalpha[ind].link;
                int mainflag = 1;
                while (mpointer)
                {
                    mainprev = mpointer;
                    mpointer = mpointer->mainlink;
                }
                main_node *mptr = malloc(sizeof(main_node));
                mptr->file_count = filecon;
                strcpy(mptr->word, word);
                mptr->mainlink = NULL;
                sub_node *prev;
                for (int i = 1; i <= filecon; i++)
                {
                    char wordcount[10], filename[30];


                    fscanf(fp, "%[^;];", wordcount);
                                        fscanf(fp, "%[^;];", filename);
                    sl_delete_element(head, filename);
                    int wordcon = atoi(wordcount);

                    sub_node *sptr = malloc(sizeof(sub_node));

                    sptr->wordcount = wordcon;
                    strcpy(sptr->filename, filename);
                    sptr->link = NULL;

                    if (i == 1)
                    {
                        mptr->sublink = sptr;
                    }
                    else
                    {
                        prev->link = sptr;
                    }
                    prev = sptr;
                }
                mainprev->mainlink = mptr;
                char waste;
                while ((waste = fgetc(fp)) != '\n')
                {
                    if (ch == EOF)
                    {
                        printf("End of file is recevied\n");
                        return 0;
                    }
                }
            }
        }
    }
    else
    {
        printf("\nThe file is not valid as it is not .txt file\n");
        return FAILURE;
    }
}
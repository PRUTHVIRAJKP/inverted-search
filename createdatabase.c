#include "inverted_search.h"

int create_data_base(Slist **head, hash_t *hashalpha)
{
    Slist *temp = *head;
    while (temp)
    {
        FILE *fp;
        fp = fopen(temp->filename, "r");
        char word[30];
        while (fscanf(fp, "%s", word) != EOF)
        {
            int ind;
            if (word[0] >= 'A' && word[0] <= 'Z')
                ind = word[0] - 'A';
            else if ((word[0] >= 'a' && word[0] <= 'z'))
                ind = word[0] - 'a';
            else
                ind = 26;
            // printf("%s ",word);
            if (hashalpha[ind].link == NULL)
            {
                main_node *mptr = malloc(sizeof(main_node));
                sub_node *sptr = malloc(sizeof(sub_node));
                mptr->file_count = 1;
                strcpy(mptr->word, word);
                mptr->mainlink = NULL;
                sptr->wordcount = 1;
                strcpy(sptr->filename, temp->filename);
                sptr->link = NULL;
                mptr->sublink = sptr;
                hashalpha[ind].link = mptr;
                continue;
            }
            else
            {
                main_node *mpointer = hashalpha[ind].link;
                main_node *mainprev = hashalpha[ind].link;
                int mainflag = 1;
                while (mpointer)
                {
                    if (strcmp(mpointer->word, word) == 0)
                    {
                        mainflag = 0;
                        sub_node *spointer = mpointer->sublink;
                        sub_node *prev = mpointer->sublink;
                        int subflag = 1;
                        while (spointer)
                        {
                            if (strcmp(spointer->filename, temp->filename) == 0)
                            {
                                spointer->wordcount = spointer->wordcount + 1;
                                subflag = 0;
                                break;
                            }
                            prev = spointer;
                            spointer = spointer->link;
                        }
                        if (subflag)
                        {
                            sub_node *sptr = malloc(sizeof(sub_node));
                            sptr->wordcount = 1;
                            strcpy(sptr->filename, temp->filename);
                            sptr->link = NULL;
                            mpointer->file_count = mpointer->file_count + 1;

                            prev->link = sptr;
                            break;
                        }
                        else
                            break;
                    }
                    mainprev = mpointer;
                    mpointer = mpointer->mainlink;
                }
                if (mainflag)
                {
                    main_node *mptr = malloc(sizeof(main_node));
                    sub_node *sptr = malloc(sizeof(sub_node));
                    mptr->file_count = 1;
                    strcpy(mptr->word, word);
                    mptr->mainlink = NULL;
                    sptr->wordcount = 1;
                    strcpy(sptr->filename, temp->filename);
                    sptr->link = NULL;
                    mptr->sublink = sptr;
                    mainprev->mainlink = mptr;
                }
            }
        }
        printf("INFO : created database of file %s successfully\n", temp->filename);
        temp = temp->link;
    }
}
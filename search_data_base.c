#include "inverted_search.h"

int search_data_base(Slist **head, hash_t *hashalpha)
{
    char word[30];
    printf("\nEnter the word you want to search: ");
    scanf("%s", word);
    int ind;
    if (word[0] >= 'A' && word[0] <= 'Z')
        ind = word[0] - 'A';
    else if ((word[0] >= 'a' && word[0] <= 'z'))
        ind = word[0] - 'a';
    else
        ind = 26;

    if (hashalpha[ind].link != NULL)
    {
        // printf("display data \n");
        main_node *mpointer = hashalpha[ind].link;
        int flag = 1;
        while (mpointer)
        {
            // printf("\nstring :[ %s ] - ", mpointer->word);
            if (strcmp(mpointer->word, word) == 0)
            {
                flag = 0;
                printf("\nWord %s is present in %d files\n", word, mpointer->file_count);
                if (mpointer->sublink != NULL)
                {
                    sub_node *spointer = mpointer->sublink;
                    while (spointer)
                    {
                        printf("In file : %s %d times\n", spointer->filename, spointer->wordcount);
                        spointer = spointer->link;
                    }
                }
            }
            mpointer = mpointer->mainlink;
        }
        if (flag)
        {
            printf("\n word [%s] is not found in the data base\n", word);
        }
        // printf("\n");
    }
    else
    {
        printf("\nword [%s] is not found in the data base\n", word);
    }
}
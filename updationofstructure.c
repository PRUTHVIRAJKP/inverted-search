#include "inverted_search.h"

void createhash(hash_t *ptr, int size)
{
    for(int i=0;i<size;i++)
    {
        ptr[i].link=NULL;
        ptr[i].key=i;
    }
}
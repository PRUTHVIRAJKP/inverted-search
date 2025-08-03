#include "inverted_search.h"

int save_data_base(Slist **head, hash_t *hashalpha)
{
    char databasefile[30];
    printf("Enter the filename of the database with .txt extension :");
    scanf("%s", databasefile);
    if (strstr(databasefile, ".txt"))
    {
        FILE *fp;
        fp=fopen(databasefile,"w");
        for (int i = 0; i < 27; i++)
        {
            if (hashalpha[i].link != NULL)
            {
                main_node *mpointer = hashalpha[i].link;
                while (mpointer)
                {


                    fprintf(fp,"#%d;%s;%d;",i,mpointer->word,mpointer->file_count);
                    if (mpointer->sublink != NULL)
                    {
                        sub_node *spointer = mpointer->sublink;
                        while (spointer)
                        {
                            fprintf(fp,"%d;%s;", spointer->wordcount,spointer->filename);
                            spointer = spointer->link;
                        }
                        fprintf(fp,"#\n");

                    }
                    mpointer = mpointer->mainlink;
                }
            }
        }
        fclose(fp);
        printf("INFO : the files %s is saved succesfully\n",databasefile);
    }
    else{
        printf("INFO : the file %s is not of .txt formet to save\n",databasefile);
    }
}

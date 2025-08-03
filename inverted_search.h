#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include <unistd.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct nodesub
{
    int wordcount;
    char filename[25];
    struct nodesub * link;
}sub_node;

typedef struct nodemain
{
    int file_count;
    char word[25];
    struct nodesub *sublink;
    struct nodemain *mainlink;
}main_node;

typedef struct hash
{
    int key;
    struct nodemain *link;
}hash_t;

typedef struct Slist
{
    char filename[35];
    struct Slist *link;
}Slist;

int insert_at_last(Slist **head, char *str);

void print_list(Slist *head);

void createhash(hash_t *ptr, int size); //updating hash table LINK with NULL ,and key with 0 to 26

int create_data_base(Slist **head, hash_t *hashalpha);

int display_data_base(Slist **head, hash_t *hashalpha);

int search_data_base(Slist **head, hash_t *hashalpha);

int save_data_base(Slist **head, hash_t *hashalpha);

int sl_delete_element(Slist **head, char *str);

int update_data_base(Slist **head, hash_t *hashalpha);

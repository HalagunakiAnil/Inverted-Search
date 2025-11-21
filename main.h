#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#ifndef MAIN_H
#define MAIN_H
#define SUCCESS 1
#define FAILURE 0
#define DATA_NOT_FOUND 2

typedef struct Slist_node
{
    char filename[20];
    struct Slist_node *link;
}Slist;

typedef struct sub_node
{
    int word_count;
    char *filename;
    struct sub_node *subnode;
}subnode;
typedef struct main_node
{
    int file_count;
    char *word;
    subnode *subnode;
    struct main_node *mainnode;
}mainnode;

/*Function prototypes below*/
int read_and_validate(int argc,char *argv[],Slist **filrname_head);
int insert_at_last(Slist **filename_head,char *filename);
void print_list(Slist *filename_head);
int create_database(mainnode **h_table ,Slist *filename_head);
int search_database(mainnode **h_table);
void display_database(mainnode **h_table);
int save_database(mainnode **h_table);
int update_database(mainnode **h_table, char *file_name);
#endif
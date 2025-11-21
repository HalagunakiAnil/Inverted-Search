#include "main.h"

void display_database(mainnode **h_table)
{
    mainnode *temp_main;
    printf("Index   Word    Filecount        FileName        WordCount\n");
    for (int i = 0; i < 27; i++)
    {
        if (h_table[i] != NULL)
        {
            temp_main = h_table[i];
            /* traverse through the mainnode*/
            while (temp_main)
            {
                printf("%d\t%s\t%d\t", i, temp_main->word, temp_main->file_count);
                subnode *temp_sub = temp_main->subnode;
                /*traverse throgh the subnode*/
                while (temp_sub)
                {
                    printf("\t%s\t\t%d", temp_sub->filename, temp_sub->word_count);
                    temp_sub = temp_sub->subnode;
                }
                printf("\n");
                temp_main = temp_main->mainnode;
            }
        }
    }
}
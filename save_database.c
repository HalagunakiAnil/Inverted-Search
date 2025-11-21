#include "main.h"

int save_database(mainnode **h_table)
{
    char user_file[50];

    // Get the file name from the user
    printf("Enter file name :");
    scanf("%s",user_file);

       // Open the file in write mode
    FILE *fptr = fopen(user_file,"w");

     // Check if the file name has a .txt extension or not
    if(!fptr)
    {
        printf("ERROR: opening file\n");
        return FAILURE;
    }

    if(!strstr(user_file,".txt"))
    {
        printf("ERROR: Please include .txt extension\n");
        return FAILURE;
    }
     // Loop through each index in the hash table
    for(int i=0;i<27;i++)
    {
        mainnode *temp_main = h_table[i];
        while(temp_main)
        {
             // Write mainnode data to file
            fprintf(fptr, "#%d;%s;%d;",i,temp_main->word,temp_main->file_count);
            subnode *temp_subnode = temp_main->subnode;
            //traverse throgh subnode
            while (temp_subnode)
            {
                fprintf(fptr, "%s;%d;",temp_subnode->filename,temp_subnode->word_count);
                temp_subnode = temp_subnode->subnode;
            }
            fprintf(fptr, "#\n");
            temp_main = temp_main->mainnode;
        } 
    }
    fclose(fptr);       //close file after writing
    return SUCCESS;
}
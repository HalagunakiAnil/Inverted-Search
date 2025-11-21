/* Name:Anil A Halagunaki
   Date :13/11/2024
  */

#include "main.h"

int main(int argc, char *argv[])
{
    Slist *filename_head = NULL;
    if (!read_and_validate(argc, argv, &filename_head))
    {
        return 0;
    }

    printf("Read and Validation Completed\n");

    mainnode *h_table[27] = {NULL};
    int flag = 0;
    int option = 0;
    do
    {
        printf("\n1. Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.Exit\nEnter Choice: ");
        scanf("%d", &option);
        printf("\n");
        
        switch (option)
        {
        case 1:
            if (create_database(h_table, filename_head) == 1)
            {
                printf("Created Database successfully\n");
                flag = 1;
            }
            else
            {
                printf("Creation of Database Failed\n");
            }
            break;
        
        case 2:
            display_database(h_table);
            break;

        case 3:
            if (search_database(h_table) == 1)
            {
                printf("Search Completed Successfully\n");
            }
            else if (search_database(h_table) == 2)
            {
                printf("Search Failed\n");
            }
            break;

        case 4:
          if(save_database(h_table) == 1)
          {
            printf("Saved database Successfully\n");
          }
          else
          {
            printf("Failed in saving database\n");
          }
            break; 
        case 5:
            if(!flag)
            { 
                char file_name[50];
                printf("Enter the Filename:");
                scanf("%s",file_name);
                update_database(h_table,file_name);
                printf("Database updated Successfully\n");
            }
            else
            {
                printf("ERROR:Cannot update after creation\n");
            }
            break;
        default:
            printf("Invalid Option\n");
            break;
        }
    }
    while (option != 6);
}
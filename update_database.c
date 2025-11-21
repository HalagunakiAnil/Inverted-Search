#include "main.h"

int update_database(mainnode **h_table, char *file_name)
{
  
  // Open the file in read mode
  FILE *fptr = fopen(file_name ,"r");
  if(!fptr)
  {
    printf("ERROR:Opening File\n");
    return FAILURE;
  } 
    // Check if the file has a ".txt" extension
  if(!strstr(file_name, ".txt"))
  {
    printf("ERRor:Please include the .txt Exension\n");
    return FAILURE;
  }

  fseek(fptr ,0 ,SEEK_END);
  if(!ftell(fptr))
  {
    printf("INFO:File is Empty\n");
    printf("Creat Database First\n");
    return FAILURE;

  }
  rewind(fptr);   // Go back to the start of the file
  char temp[50];
  fscanf(fptr, "%s" ,temp);

      // Check if the file starts with '#'
  if(temp[0] != '#')
  {
    printf("ERROR: File does not start with #");
    return FAILURE;
  }

  
  char *token;
  int index =0,filecount = 0, wordcount = 0;
  while(fscanf(fptr ,"%s" ,temp) != EOF)
  {

    // If the line starts with '#', it's a new entry
    if(temp[0] == '#')
    {
        token = strtok(temp+1 , ";");    // Get index
        index = atoi(token);

        token = strtok(NULL ,";");       // Get word
        char *word =strdup(token);

        token = strtok(NULL ,";");        // Get file count
        filecount = atoi(token);

        /* Creat main node*/
        mainnode *mnode = h_table[index];
        mainnode *prev = NULL;

        int word_found = 0;

                // Traverse main node list to check if the word exists
        while(mnode)
        {
          if(strcmp(mnode -> word, word) == 0)
          {
            for(int i = 0; i < filecount ; i++)
            {
              token = strtok(NULL, ";");
              char *filename = strdup(token);

              token = strtok(NULL, ";");
              wordcount = atoi(token);

              subnode *snode = mnode -> subnode;
              int file_found = 0;
                // Traverse subnode list to check if the filename exists
              while(snode)
              {
                if(strcmp(snode->filename ,filename) == 0)
                {
                  snode -> word_count += wordcount;
                  file_found = 1;
                  break;
                }
                 
                  // If last subnode, add a new subnode for the new file
                if(snode->subnode == NULL)
                {
                  subnode *new_subnode = malloc(sizeof(subnode));
                  new_subnode->word_count = wordcount;
                  new_subnode ->filename = malloc(strlen(filename) + 1);
                  strcpy(new_subnode->filename, filename);
                  new_subnode->subnode = NULL;
                  snode ->subnode = new_subnode;
                  mnode->file_count++;
                  break;
                }
                snode = snode -> subnode;
              }

               // If filename not found, add a new subnode at the start
              if(!file_found)
              {
                subnode *new_subnode = malloc(sizeof(subnode));
                new_subnode -> word_count = wordcount;
                new_subnode -> filename = malloc(strlen(filename) + 1);
                strcpy(new_subnode -> filename, filename);
                new_subnode -> subnode = mnode -> subnode;
                mnode -> subnode = new_subnode;
                mnode -> file_count++;
              }
                    
            }
            word_found = 1;
            break;
          }
          prev = mnode;
          mnode = mnode -> mainnode;
        }

                  // If word not found, create a new main node for the word
              if (!word_found)
              {
                mainnode *new_main = malloc(sizeof(mainnode));
                new_main -> word = malloc(strlen(word) + 1);
                strcpy(new_main -> word, word);
                new_main -> file_count = filecount;
                new_main -> mainnode = h_table[index];
                h_table[index] = new_main;

                 // Create subnodes for each file entry
                for (int i = 0; i < filecount; i++)
                {
                    token = strtok(NULL, ";");
                    char *filename = strdup(token);

                    token = strtok(NULL, ";");
                    wordcount = atoi(token);

                    subnode *new_sub = malloc(sizeof(subnode));
                    new_sub -> word_count = wordcount;
                    new_sub -> filename = malloc(strlen(filename) + 1);
                    strcpy(new_sub -> filename, filename);
                    new_sub -> subnode = new_main -> subnode;
                    new_main -> subnode = new_sub;
                }
            }
        }
    }
    fclose(fptr);    // Close the file
    return SUCCESS;
}
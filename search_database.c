#include "main.h"

int search_database(mainnode **h_table)
{
    char word_input[50];

    printf("Enter a word: ");
    scanf("%s", word_input);
   /* calculate index value*/
    int index = tolower(word_input[0]) % 97;      
    mainnode *main = h_table[index];

    if (main == NULL)
    {
        printf("Word %s not found\n", word_input);
        return DATA_NOT_FOUND;
    }
   // Traverse through the mainnode list at this index
    while (main)
    {
         // Compare the word with current mainnode's word
        if (!strcmp(main -> word, word_input))
        {
            subnode *sb = main -> subnode;
            printf("Word %s is present in:\n", word_input);
            while (sb)
            {
                printf("In %s for %d times\n", sb -> filename, sb -> word_count);
                sb = sb -> subnode;
            }
            return SUCCESS; 
        }
        main = main -> mainnode; 
    }

       // Word not found in the database
    printf("Word %s not found.\n", word_input);
    return DATA_NOT_FOUND;
}
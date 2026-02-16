
/*
 * Function : create_main_node
 * Purpose  : Creates or updates main and sub linked list nodes for a word.
 * Input    : ptr      - array of main node pointers
 *            index    - hash index of the word
 *            str      - word to insert
 *            filename - file containing the word
 * Output   : Updates the inverted search database
 */


#include "header.h"


void create_main_node(main_node *ptr[27], int index, char *str, char *filename)
{
    /* CASE 1: First node at this index */
    if (ptr[index] == NULL)
    {
        main_node *new = malloc(sizeof(main_node));

        new->word = malloc(strlen(str) + 1);
        strcpy(new->word, str);              // copy the word in to database of main node

        new->file_count = 1;
        new->main_link = NULL;

        sub_node *sub = malloc(sizeof(sub_node));
        sub->file = malloc(strlen(filename) + 1);
        strcpy(sub->file, filename); // copy the file name in the dynamic memory
        sub->word_count = 1;
        sub->sub_link = NULL;

        new->sub_link = sub;

        
        if(index != 26)
        {
          ptr[index] = new;
        }
        else
        {
           ptr[26] = new;
        }
        return;
    }

    /* CASE 2: Traverse existing main nodes */
    main_node *temp = ptr[index];
    main_node *prev = NULL;

    while (temp != NULL)
    {
        /* Word already exists */
        if (strcmp(temp->word, str) == 0)
        {
            sub_node *temp1 = temp->sub_link;

            while (temp1 != NULL)
            {
                /* Same file found */
                if (strcmp(temp1->file, filename) == 0)
                {
                    temp1->word_count++;
                    return;
                }

                if (temp1->sub_link == NULL)
                    break;

                temp1 = temp1->sub_link;
            }

            /* File not found → create new sub node */
            sub_node *sub1 = malloc(sizeof(sub_node));
            sub1->file = malloc(strlen(filename) + 1);
            strcpy(sub1->file, filename);  // copy the file name in the dynamic memory
            sub1->word_count = 1;
            sub1->sub_link = NULL;

            temp1->sub_link = sub1;
            temp->file_count++;
            return;
        }

        prev = temp;
        temp = temp->main_link;
    }

    /* CASE 3: Word not found → create new main node */
    main_node *new2 = malloc(sizeof(main_node));

    new2->word = malloc(strlen(str) + 1);
    strcpy(new2->word, str);

    new2->file_count = 1;
    new2->main_link = NULL;

    sub_node *sub_1 = malloc(sizeof(sub_node));
    sub_1->file = malloc(strlen(filename) + 1);
    strcpy(sub_1->file, filename);
    sub_1->word_count = 1;
    sub_1->sub_link = NULL;

    new2->sub_link = sub_1;  // storing the new sub node address in a new main node 

    prev->main_link = new2; // stroing the new main node addres in previous node of main node
}

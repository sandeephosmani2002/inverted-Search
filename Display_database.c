/*
 * Function : display_database
 * Purpose  : Displays the inverted search database in a readable format.
 * Input    : arr - array of main node pointers
 * Output   : Prints database contents to the console
 */



#include "header.h"



void display_database(main_node *arr[27])
{
    printf("\n----------------------------------------------------------------\n");
    printf("| %-5s | %-10s | %-10s | %-15s | %-10s |\n",
           "Index", "Word", "FileCount", "FileName", "WordCount");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++)
    {
        main_node *m = arr[i];

        while (m)
        {
            sub_node *s = m->sub_link;
            int first = 1;

            while (s)
            {
                if (first)
                {
                    printf("| %-5d | %-10s | %-10d | %-15s | %-10d |\n",
                           i, m->word, m->file_count,
                           s->file, s->word_count);
                    first = 0;
                }
                else
                {
                    printf("| %-5s | %-10s | %-10s | %-15s | %-10d |\n",
                           "", "", "", s->file, s->word_count);
                }
                s = s->sub_link;
            }

            /* Horizontal line after each word */
            printf("------------------------------------------------------------------\n");

            m = m->main_link;
        }
    }
}


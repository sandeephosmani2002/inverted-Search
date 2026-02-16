
/*
 * Function : Search_database
 * Purpose  : Searches for a given word in the database and displays results.
 * Input    : arr - database array
 *            str - word to search
 * Output   : Returns SUCCESS if found, FAILURE otherwise
 */

#include "header.h"

int Search_database(main_node *arr[27], char *str)
{
    int flag = 0;

    for (int i = 0; i < 27; i++)
    {
        main_node *m = arr[i];
        while (m)
        {
            if (strcmp(m->word, str) == 0)
            {
                /* Print header only once */
                if (flag == 0)
                {
		    printf("\nThe word is present in this files :");
                    printf("\n----------------------------------------------------------\n");
                    printf("| %-10s | %-10s | %-15s | %-10s |\n",
                           "Word", "FileCount", "FileName", "WordCount");
                    printf("----------------------------------------------------------\n");
                }

                flag = 1;

                sub_node *s = m->sub_link;
                int first = 1;

                while (s)
                {
                    if (first)
                    {
                        printf("| %-10s | %-10d | %-15s | %-10d |\n",
                               m->word, m->file_count,
                               s->file, s->word_count);
                        first = 0;
                    }
                    else
                    {
                        printf("| %-10s | %-10s | %-15s | %-10d |\n",
                               "", "", s->file, s->word_count);
                    }
                    s = s->sub_link;
                }

                /* Line after one word */
                printf("----------------------------------------------------------\n");
            }
            m = m->main_link;
        }
    }

    if (flag == 0)
        return FAILURE;

    return SUCCESS;
}


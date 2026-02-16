/*
 * Function : free_database
 * Purpose  : Frees all dynamically allocated memory used by the database.
 * Input    : arr - database array
 * Output   : Prevents memory leaks before program termination
 */


#include "header.h"

void free_database(main_node *arr[27])
{
    for (int i = 0; i < 27; i++)
    {
        main_node *m = arr[i];

        while (m)
        {
            main_node *m_next = m->main_link;

            /* Free sub-nodes */
            sub_node *s = m->sub_link;
            while (s)
            {
                sub_node *s_next = s->sub_link;

                free(s->file);   // strdup memory
                free(s);         // sub_node itself

                s = s_next;
            }

            free(m->word);   // strdup memory
            free(m);         // main_node itself

            m = m_next;
        }

        arr[i] = NULL;
    }
}

int sl_delete_list(f_list **head)
{
    if(*head == NULL)
    {
        return FAILURE;
    }
	while (*head != NULL)		
	{
	    	f_list *temp = *head;
	        *head = (*head)->link;
	        free(temp);
	}
	return SUCCESS;
}

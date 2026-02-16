/*
 * Function : load_database
 * Purpose  : Loads the inverted search database from a backup file.
 * Input    : arr      - database array
 *            filename - backup file
 *            head     - file linked list
 * Output   : Recreates the database in memory
 */


#include "header.h"

void load_database(main_node *arr[27], char *filename,f_list** head)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Unable to open database file\n");
        return;
    }

    int index, file_count;
    char word[50];

    while (fscanf(fp, "#%d;%49[^;];%d;", &index, word, &file_count) == 3)
    {
        /* Create main node */
        main_node *m = malloc(sizeof(main_node));
        m->word = malloc(strlen(word) + 1);
        strcpy(m->word, word);
        m->file_count = file_count;
        m->sub_link = NULL;
        m->main_link = NULL;

        /* Insert main node */
        if (arr[index] == NULL)
            arr[index] = m;
        else
        {
            main_node *temp = arr[index];
            while (temp->main_link)
	    {
                temp = temp->main_link;
	    }
            temp->main_link = m;
        }

        /* Create sub nodes */
        sub_node *prev = NULL;

        for (int i = 0; i < file_count; i++)
        {
            char fname[50];
            int wcount;

            fscanf(fp, "%49[^;];%d;", fname, &wcount);

            sub_node *s = malloc(sizeof(sub_node));
            s->file = malloc(strlen(fname) + 1);
            strcpy(s->file, fname);
            s->word_count = wcount;
            s->sub_link = NULL;

            if (m->sub_link == NULL)
                m->sub_link = s;
            else
                prev->sub_link = s;

            prev = s;
        }
	fscanf(fp, "#");
	fscanf(fp,"\n");
    }

    fclose(fp);



     

     f_list *temp = *head;
     f_list *next;

     while (temp)
     {
         next = temp->link;   // save next 

         if (file_exists_in_db(arr, temp->name))
         {
              sl_delete_element(head, temp->name);
         }

         temp = next;
     }
     
     //create_data_base(arr,*head);

}


/*
 * Function : sl_delete_element
 * Purpose  : Deletes a specific filename from the file linked list.
 * Input    : head     - pointer to file list
 *            filename - filename to delete
 * Output   : Returns SUCCESS or FAILURE
 */

int sl_delete_element(f_list **head,char* filename)
{
    if(*head == NULL)
    {
        return FAILURE;
    }
    if(strcmp((*head)->name,filename)== 0)
    {
        return sl_delete_first(head);
    }
    f_list *temp = *head;
    while(temp->link != NULL)
    {
        if(strcmp(temp->link->name,filename)==0)
        {
            f_list *del = temp->link;
            temp->link = del->link;
            free(del);
            return SUCCESS;
        }
        temp = temp->link;
    }
    return 0;
}

int sl_delete_first(f_list **head)
{
	if(*head == NULL)
	{
	    return FAILURE;
	}
	f_list *temp = *head;
	*head = temp->link;
	free(temp);

	return SUCCESS;

}


/*
 * Function : file_exists_in_db
 * Purpose  : Checks whether a file is already indexed in the database.
 * Input    : arr      - database array
 *            filename - filename to check
 * Output   : Returns 1 if exists, 0 otherwise
 */

int file_exists_in_db(main_node *arr[27], char *filename)
{
    for (int i = 0; i < 27; i++)
    {
        main_node *m = arr[i];
        while (m)
        {
            sub_node *s = m->sub_link;
            while (s)
            {
                if (strcmp(s->file, filename) == 0)
                {
                    return 1;   // found
                }
                s = s->sub_link;
            }
            m = m->main_link;
        }
    }
    return 0;   // not found
}






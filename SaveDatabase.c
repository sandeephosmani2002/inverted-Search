
/*
 * Function : save_database
 * Purpose  : Saves the inverted search database to a backup file.
 * Input    : arr  - database array
 *            data - backup filename
 * Output   : Returns SUCCESS after saving
 */


#include "header.h"

int save_database(main_node *arr[27],char* data)
{
   
    FILE* db = fopen(data,"w");
    if(db == NULL)
    {
	    printf("the file can't open\n");
	    return FAILURE;
    }
    
    fprintf(db,"#");
    for (int i = 0; i < 27; i++)
    {
        main_node *m = arr[i];
        while (m)
        {
            fprintf(db,"%d;%s;%d;", i, m->word, m->file_count);
            sub_node *s = m->sub_link;
            while (s)
            {
                fprintf(db,"%s;%d;", s->file, s->word_count);
                s = s->sub_link;
            }
	    fprintf(db,"#");
            fprintf(db,"\n");
           if( i != 26)
	   {
	     fprintf(db,"#");
	   }
            m = m->main_link;
	  
        }
	
    }
    fclose(db);
    return SUCCESS;
}


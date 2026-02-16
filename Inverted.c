#include "header.h"

/*
 * Function : read_and_validation_CLA
 * Purpose  : Reads command-line arguments, validates .txt files,
 *            and stores valid filenames into a linked list.
 * Input    : argc - argument count
 *            argv - argument vector
 *            head - pointer to file linked list
 * Output   : Returns SUCCESS after validation
 */

int read_and_validation_CLA(int argc, char *argv[], f_list **head)
{
    for (int i = 1; i < argc; i++)
    {
        char *ext = strstr(argv[i], ".txt");
	
        if (ext == NULL || strcmp(ext, ".txt") != 0)
	{
	    printf("Invalid file extension: %s\n", argv[i]);
            continue;
	}
	else if(strcmp(ext,".txt")==0)
	{

            int status = check_exist_empty_duplicate(argv[i], i, argv);

            if (status == 2)
            {
                insert_at_last(head, argv[i]);   // FIRST TIME → insert
            }
            else if (status == 1)
            {
                printf("Duplicate file ignored: %s\n", argv[i]);
            }
	}
    }
    return SUCCESS;
}

/*
 * Function : check_exist_empty_duplicate
 * Purpose  : Checks whether the given file exists, is empty,
 *            or is duplicated in command-line arguments.
 * Input    : str  - filename
 *            size - number of arguments
 *            argv - argument vector
 * Output   : Returns -1 (invalid), 1 (duplicate), 2 (valid)
 */

int check_exist_empty_duplicate(char *fname, int pos, char *argv[])
{
    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
    {
        printf("File %s does not exist\n", fname);
        return -1;
    }

    if (fgetc(fp) == EOF)
    {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    /* Check duplicate only in previous arguments */
    for (int i = 1; i < pos; i++)
    {
        if (strcmp(fname, argv[i]) == 0)
            return 1;   // duplicate
    }

    return 2;   // first occurrence (valid)
}

/*
 * Function : insert_at_last
 * Purpose  : Inserts a filename node at the end of the file linked list.
 * Input    : head  - pointer to file list
 *            fname - filename to insert
 * Output   : Returns SUCCESS or FAILURE
 */


int insert_at_last(f_list **head, char *fname)
{
    f_list *new = malloc(sizeof(f_list));
    if (!new)
        return FAILURE;

    new->name = fname;
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    f_list *temp = *head;
    while (temp->link)
        temp = temp->link;

    temp->link = new;
    return SUCCESS;
}

/*
 * Function : print
 * Purpose  : Displays all filenames stored in the file linked list.
 * Input    : head - pointer to file list
 * Output   : Prints filenames on the console
 */

void print(f_list *head)
{
    printf("Successful: inserting file name : ");
    while (head)
    {
        printf("%s  ", head->name);
        head = head->link;
    }
    printf("into file linked list\n\n");
}




/*
 * Function : create_data_base
 * Purpose  : Reads words from files and builds the inverted search database.
 * Input    : ptr  - array of main node pointers
 *            head - file linked list
 * Output   : Returns SUCCESS after database creation
 */

int create_data_base(main_node *ptr[27], f_list *head)
{
    char str[50];

    while (head)
    {
        FILE *fp = fopen(head->name, "r");
        if (!fp)
        {
            head = head->link;
            continue;
        }

        while (fscanf(fp, "%s", str) == 1)
        {
            int index = check_upper_lower(str[0]);
            create_main_node(ptr, index, str, head->name);
        }
        fclose(fp);
        head = head->link;
    }
    return SUCCESS;
}


/*
 * Function : check_upper_lower
 * Purpose  : Determines index based on the first character of a word.
 * Input    : first_ch - first character of the word
 * Output   : Returns index (0–25 for A–Z, 26 for others)
 */

int check_upper_lower(char ch)
{
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';
    else if (ch >= 'A' && ch <= 'Z')
        return ch - 'A';
    else
        return 26;
}



/*
 * Function : validate_back_up_file
 * Purpose  : Validates the format of the backup file before saving.
 * Input    : file - backup filename
 * Output   : Returns SUCCESS if valid, FAILURE otherwise
 */

int validate_back_up_file(char *file)
{
        char *ptr = strstr(file, ".txt");
        if(ptr != NULL && strcmp(ptr, ".txt") == 0)
        {
                if(strlen(file) > 4)
		{
                        return SUCCESS;
		}
                else
                {
                        printf("File name is not mentioned only the extension is mentioned!!\n");
                        return FAILURE;
                }
        }
	else
	{
		printf("Error:   --- invalid File Extention:\n");
		printf("Error:   --- data not saved \n");
		printf("-> Give '.txt' file for save the data!!!\n\n ");
	}
}



/*
 * Function : validate_loading_file
 * Purpose  : Validates the backup file before loading the database.
 * Input    : filename - backup file
 * Output   : Returns SUCCESS if valid
 */


int validate_loading_file(char* filename)
{
        if(strlen(filename) > 4)
        {
                char *ptr = strstr(filename, ".txt");
                if(ptr != NULL && strcmp(ptr, ".txt") == 0)
                {
                        FILE *fptr = fopen(filename, "r");
                        if(fptr == NULL)
                        {
                                printf("Entered BackUp file is not available in the present directory!!!\n");
                                return FAILURE;
                        }
                        else
                        {
                                char line[1024];
                                char ch;
                                int flag = 1;
                                while((ch = fgetc(fptr)) != EOF)
                                {
                                        int i = 0;
                                        while(ch != '\n' && ch != EOF)
                                        {
                                                line[i++] = ch;
                                                ch = fgetc(fptr);
                                        }
                                        line[i] = '\0';

                                        if (i == 0)
                                                continue;

                                        if(line[0] != '#' || line[i - 1] != '#')
                                        {
                                                flag = 0;
                                                fclose(fptr);
                                                return FAILURE;
                                        }
                                }
                                if(flag == 1)
                                {
                                        fclose(fptr);
                                        return SUCCESS;
                                }
                        }
                }
                else
                {
                        printf("Error : BackUp file mentioned is not of .txt extension!!!\n");
                        return FAILURE;
                }
        }
        else
        {
                printf("Error : The length of the BackUp file should be more than 4!!!\n");
                return FAILURE;
        }
}

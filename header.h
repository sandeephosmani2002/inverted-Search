#ifndef INVERT_t
#define INVERT_t


#include<stdio.h>
#include<string.h>
#include<stdlib.h>


#define SUCCESS 1
#define FAILURE 0


typedef struct node          // structure for the files for commond line inputs 
{
    char* name;
    struct node *link;
}f_list;

typedef struct node2         // stucture for the sub node 
{
    char* file;
    int word_count;
    struct node2 *sub_link;
}sub_node;

typedef struct node1        // structure for the main node
{
    int file_count;
    char* word;
     
    sub_node *sub_link;
    struct node1 *main_link;
}main_node;

//1. read_and_validation_CLA()
// → Reads command-line arguments, validates .txt files, and stores valid filenames in a linked list.
int read_and_validation_CLA(int argc,char* argv[],f_list** head);

//2. check_exist_empty_duplicate()
// → Checks whether a file exists, is empty, or is duplicated in the command-line arguments.
int check_exist_empty_duplicate(char* str,int size,char* argv[]);

//3. insert_at_last()
//→ Inserts a validated filename at the end of the file linked list.
int insert_at_last(f_list **head,char* fname);

//4. print()
// → Displays all validated filenames stored in the linked list.
void print(f_list *head);

//5. check_upper_lower()
// → Determines the index (0–26) based on the first character of a word.
int check_upper_lower(char first_ch);

//6. create_data_base()
//→ Reads words from input files and builds the inverted search database.
int create_data_base(main_node* ptr[27],f_list* head);

//7. create_main_node()
//→ Creates or updates main and sub linked list nodes for each indexed word.
void create_main_node(main_node* ptr[27],int index,char* str,char* filename);

//8. display_database()
//→ Displays the complete inverted search database in a structured format.
void display_database(main_node *arr[27]);

//9. Search_database()
//→ Searches for a given word and displays the files and word counts where it exists.
int Search_database(main_node *arr[27],char* str);

//10. save_database()
//    → Saves the inverted search database into a backup file.
int save_database(main_node *arr[27],char* data);

//11. load_database()
//→ Loads the database from a backup file into memory.
void load_database(main_node *arr[27], char *filename,f_list** head);

//12. validate_back_up_file()
//→ Validates the backup file format before saving the database.
int validate_back_up_file(char *file);

//13. validate_loading_file()
//→ Validates the backup file format before loading the database.
int validate_loading_file(char* filename);

//14. sl_delete_element()
//→ Deletes a specific filename from the file linked list.
int sl_delete_element(f_list **head,char* filename);

//15. sl_delete_first()
//→ Deletes the first node of the file linked list.
int sl_delete_first(f_list **head);

//16. file_exists_in_db()
//→ Checks whether a file is already present in the database.
int file_exists_in_db(main_node *arr[27], char *filename);

//17. free_database()
//→ Frees all dynamically allocated memory before program termination.
void free_database(main_node *arr[27]);
int sl_delete_list(f_list **head);


#endif

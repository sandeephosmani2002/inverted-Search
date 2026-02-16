/***********************************************************************************************************************************************************
NAME = SANDEEP HOSMANI                                                                                                                                     *
PROJECT = INVERTED SEARCH                                                                                                                                  *
DATE = 22/12/25                                                                                                                                            *
************************************************************************************************************************************************************
DECRIPTION : "--- INVERTED SEARCH ---   "                                                                                                                  *
          	1. Developed a text file indexing and database system using the C programming language.                                                    *
                                                                                                                                                           *
	  	2. Accepted multiple .txt files via command-line arguments with proper validation.                                                         *
                                                                                                                                                           *                3. Detected and handled missing, empty, and duplicate files during input processing.                                                       *
                                                                                                                                                           *
          	4. Extracted words from files and categorized them based on starting alphabet (A–Z, others).                                               *
                                                                                                                                                           *
          	5. Implemented a hash-table–like structure using an array of 27 linked lists.                                                              *
                                                                                                                                                           *
          	6. Designed a main linked list to store unique words with file occurrence counts.                                                          *
                                                                                                                                                           *
          	7. Used sub linked lists to track file-wise word frequency for each word.                                                                                                                                                                                                                              *
          	8. Supported displaying the database in a structured and readable format. 
                                                                                                                                                           *
          	9. Enabled saving the database to a file using formatted file output.                                                                      *
                                                                                                                                                           *
          	10.Implemented dynamic memory management with complete cleanup before program termination.                                                 * 
***********************************************************************************************************************************************************/




#include "header.h"


int main(int argc, char *argv[])
{
    f_list *head = NULL;
    main_node *ptr[27] = {NULL};

    // checking the arguments
    if(argc>1)
    {
	     // validating the inputs
             if(read_and_validation_CLA(argc, argv, &head) == SUCCESS)
             {  
	          print(head);
             }
    }
    else
    {
	    
	    printf("Error: Invalid input arguments...\n");
            printf("Usage: %s <.txt files>\n", argv[0]);
	    return 0;
    }
   

    
  int Status = 0; // this variable indicates the operation create as to be done in ones
  int update = 0; // this variable indicates the operation update as to be done in ones
  int choice;

  do
  {
    printf("-----------------------\n");
    printf("INVERTED SEARCH MENU:\n");
    printf("-----------------------\n");
    printf("Select your choice among following options:\n\n");
    printf("1. Create Database\n2. Display Database\n3. Update Database\n4. Search\n5. Save Database\n6. Exit\n\n");

   
    printf("Enter your choice:\n");
    scanf("%d",&choice);

    

    printf("\n");
    switch(choice)
    {
           case 1 :
		   if(Status == 0)
		   {
		         if(create_data_base(ptr, head) == SUCCESS)  // creating the database
		         {
			      printf("The Database Is Create\n\n");
			      Status = 1;
		         }
		         else
		         {
			      printf("the Database not created\n\n");
		         }
		   }                                                          // ones the database is created than it will not alow
									      // create again
		   else
		   {
			    printf("the Database is not Empty\n\n");
		   }
		   break;
	   case 2:
		    display_database(ptr); //       display the database
		    break;
	   case 3:
		    if(Status == 0 && update == 0)
		    {
		        char strp[20];
		        printf("Enter the back file name: ");
		        scanf("%s",strp);
		        if(validate_loading_file(strp) == SUCCESS) // validating the input .txt file input
		        {
		            load_database(ptr,strp,&head);                 // updating the database
			    printf("Successfully loaded the data\n\n"); 
			    update = 1;
			    
		        }
		        else
		        {
			    printf("Udating Failed\n\n");
		        }
		    }
		    else
		    {
		            printf("Already the database created\n\n");
		    }
		    break;
	   case 4:
		    char str[50];
		    printf("Enter the word you want to search: ");
		    scanf("%s",str);
                    if(Search_database(ptr,str) == FAILURE) // searching in the database
		    {
			    printf("The Data is not present\n\n");
		    }
		    break;
	   case 5:
		    char org[20];
		    printf("the file name to save data: ");
		    scanf("%s",org);
		    if(validate_back_up_file(org) == SUCCESS)
		    {
                          if(save_database(ptr,org) == SUCCESS) // saving the database
			  {
				  printf("The data is saved in %s successfully..\n\n",org);
			  }
		    }
		    break;
	   case 6:
		    printf("Exiting....\n\n");
		    free_database(ptr);  //         free the memory
                    sl_delete_list(&head);
		    break;
	   default:
		   printf("invalid choice:\n\n");


    }
  }while(choice != 6);


    return 0;
}



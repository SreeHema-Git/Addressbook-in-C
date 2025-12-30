/*Name: S.SRI HEMAMBICA   
  Date:21-09-2025     
  Description: This Address Book Project in C is a console-based application that helps users store and manage their contacts easily.
                It consists of functionalities like
                Add Contact :      Lets the user add new contacts with details like name, phone number, and email.
                Edit Contact :     Allows updating existing contact details like name, phone, or email.
                Delete Contact :   Provides an option to remove a contact permanently from the address book.
                                   After deletion, the list is reorganized so there are no empty spaces left.
                Search Contact :   Lets the user quickly find a contact by name, phone number, or email.
                                   Displays the matching contact details clearly in a tabular format.
                Display Contacts : Shows all saved contacts in a neatly formatted table arranged in alphabetical order with serial numbers
                Validations:       Ensures correct formats for name, phone number, and email.
                                   Prevents duplicates by checking if phone/email already exist before saving.
                File Handling :    Stores contacts in a text file (contact.txt) to preserve data across program runs.
                                   Automatically loads contacts from the file at starting and saves changes after clicking save or save and exit option.
               The project ensures data accuracy through input validations (like checking duplicate phone numbers,emails and valid email,phono,name formats) 
               and provides a menu-driven interface for easy navigation.*/ 
               
 
 
 
 
#include <stdio.h>//standard input/output library preprocessor directive
#include "contact.h"// preprocessor directive of user defined contact.h file
#include <unistd.h> // for sleep() and usleep() functions (milli seconds gap)



int main()//start of the program
{
    
    int option;//stores the user's menu choice
    AddressBook addressbook;// initialising memory for Addressbook structure
    addressbook.contact_count = 0;//initialising contact count as 0 initially
    load_contacts(&addressbook);//loading contacts into structure
    // init_intitalization(&addressbook);
    
    while (1)//while loop until the program terminates 
    {
        //Displaying address book menu
        printf("+--------------------------------------+\n");
        printf("|      📖 " CYAN "Address Book Menu" RESET "            |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Add Contact                      |\n");
        printf("|  2. Search Contact                   |\n");
        printf("|  3. Edit Contact                     |\n");
        printf("|  4. Delete Contact                   |\n");
        printf("|  5. Display Contacts                 |\n");
        printf("|  6. Save Contacts                    |\n");
        printf("|  7. Exit                             |\n");
        printf("+--------------------------------------+\n");

        printf("Enter the option : ");
        scanf("%d", &option);//scaning option
        int output;

        switch (option) 
        {
            case 1:
            {
                char choice = 'Y'; // initialize with 'Y' to enter the loop by default at the very first time 
                while(choice == 'Y' || choice == 'y')
                {
                    output = create_contact(&addressbook);//calling create contact function
                    if(output)//when function returns 1
                    {
                        printf(GREEN "-------------------------------------\n");
                        printf("Contact Details saved successfully\n");
                        printf("-------------------------------------\n" RESET);
                    }
                    else//in my code which is in create_contact i havent implemented return 0 so this is not needed but for future implementation i kept it
                    {
                        printf(RED "------------------------------\n");
                        printf("Contact Details saving Failed\n");
                        printf("------------------------------\n" RESET);
                    }

                    // Ask user if they want to add another contact
                    printf(MAGENTA"\nDo you want to add another contact? (Y/N): "RESET);
                    scanf(" %c", &choice);  //  the space before %c to consume leftover newline
                }
                break;
            }


            case 2:
            {
                char choice = 'Y';// initialize with 'Y' to enter the loop by default at the very first time 
                while (choice == 'Y' || choice == 'y') 
                {
                    //printing the search menu
                    printf("+--------------------------------------+\n");
                    printf("|           Search Contact Menu        |\n");
                    printf("+--------------------------------------+\n");
                    printf("|  1. Search by Name                   |\n");
                    printf("|  2. Search by Mobile Number          |\n");
                    printf("|  3. Search by Mail ID                |\n");
                    printf("|  4. Exit                             |\n");
                    printf("+--------------------------------------+\n");
                    printf("Enter your option: ");
                    output=search_contacts(&addressbook);//calling search contact function
                    if(output==1)
                    {
                        printf("---------------------\n");
                        printf(GREEN"Search done Successfully\n"RESET);
                        printf("---------------------\n");
                    }
                    else if(output==0)
                    {
                        printf("---------------------\n");
                        printf(RED"Searching Details Failed\n"RESET);
                        printf("---------------------\n");
                    }
                    else if (output == -3) // returned from sub-search exit
                    {
                        continue; // just re-show Search Menu again
                    }
                    else if(output==-2)
                    {
                        printf("---------------------\n");
                        printf(BLUE"Exited Search Menu\n"RESET);
                        printf("---------------------\n");
                        break;//out of loop
                    }
                    // ask if user wants another search
                    printf(MAGENTA"\nDo you want to search another contact? (Y/N): "RESET);
                    scanf(" %c", &choice);   
                }
                break;
            }
       
            case 3:
            {
                char choice='Y';// initialize with 'Y' to enter the loop by default at the very first time 
                while(choice == 'Y' || choice == 'y')
                {

                //edit contact menu
                    printf("+----------------------------------------------------------------+\n");
                    printf("|                        Edit Contact Menu                       |\n");
                    printf("+----------------------------------------------------------------+\n");
                    printf("|  1. Name                                                       |\n");
                    printf("|  2. Mobile Number                                              |\n");
                    printf("|  3. Mail ID                                                    |\n");
                    printf("|  4. Exit                                                       |\n");
                    printf("+----------------------------------------------------------------+\n");
                    printf("Enter the option with which you want to search the contact to edit: ");
                    

                    output=edit_contact(&addressbook);//calling edit contact function
                    if(output==1)
                    {
                        printf("--------------------------------\n");
                        printf(GREEN"Edited Contact Successfully\n"RESET);
                        printf("--------------------------------\n");
                    }
                    else if(output==0){
                        printf("--------------------------------\n");
                        printf(RED"Editing Contact Failed\n"RESET);
                        printf("--------------------------------\n");
                    }
                    else if (output == -3 ||output==-1) // returned from edit search exit
                    {
                            continue; // just re-show Edit Menu again
                    }
                    else if (output == -2)
                    {
                        printf("--------------------------------\n");
                        printf(BLUE"Returning to main menu...\n"RESET);
                        printf("--------------------------------\n");
                        break;
                    }
                   // Ask user if they want to edit another contact
                    printf(MAGENTA"\nDo you want to edit another contact? (Y/N): "RESET);
                    scanf(" %c", &choice);
                }
                break;

            }

            case 4:
            {
                char choice='Y';// initialize with 'Y' to enter the loop by default at the very first time 
                while(choice == 'Y' || choice == 'y')
                {
                    //displaying delete contact menu
                    printf("+------------------------------------------------------------------+\n");
                    printf("|                        Delete Contact Menu                       |\n");
                    printf("+------------------------------------------------------------------+\n");
                    printf("|  1. Name                                                         |\n");
                    printf("|  2. Mobile Number                                                |\n");
                    printf("|  3. Mail ID                                                      |\n");
                    printf("|  4. Exit                                                         |\n");
                    printf("+------------------------------------------------------------------+\n");
                    printf("Enter the option with which you want to search the contact to delete: "); /* Providing menu */
                    
                    output=delete_contact(&addressbook);//calling delete contact function
                    if(output==1)
                    {
                        printf("--------------------------------\n");
                        printf(GREEN"Deleted Contact Successfully\n"RESET);
                        printf("--------------------------------\n");
                    }
                    else if(output==0){
                        printf("--------------------------------\n");
                        printf(RED"Deleting Contact Failed\n"RESET);
                        printf("--------------------------------\n");
                    }
                    else if (output == -3||output==-1) // returned from sub-search exit//-1 in case of no matching contact found
                    {
                           continue;
                    } // just re-show Search Menu again
                    
                    else if(output ==-2)
                    {
                        printf("--------------------------------\n");
                        printf(BLUE"Returning to main menu...\n"RESET);
                        printf("--------------------------------\n");
                        break;
                    }
                    // Ask user if they want to add another contact
                    printf(MAGENTA"\nDo you want to delete another contact? (Y/N): "RESET);
                    scanf(" %c", &choice);
                    
                }
                break;
            }
 
            case 5:
                {
                    //calling list_contacts function
                    list_contacts(&addressbook); // display all saved contacts
                    printf(GREEN"Contacts displayed successfully\n"RESET);
                    break;
                }

        case 6:
        {
            printf("Saving contacts...\n");
            //calling save_contacts function to save the changes into file
            save_contacts(&addressbook);
            sleep(1);//for a gap of 1 millisecond
            printf(GREEN"Contacts Saved successfully\n"RESET);
            break;
        }
        case 7:
        //save and exit which is for saving changes into file
            printf("INFO : Save and Exit...\n");
            save_contacts(&addressbook);//calling save_contacts function to save the changes into file
            printf(GREEN"Contacts Saved successfully\n"RESET);
            return 0;

        default:
            printf(YELLOW"Invalid option! Try again.\n"RESET);//in case the user gives an invalid option
            break;
        }
    }
    return 0;
}

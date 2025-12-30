#include <stdio.h>// standard header file for input/output functions
#include "contact.h"//userdefined header file where function,structure declarations are there
#include<string.h>//standard header file for string operations
#include<ctype.h>//standard header file for character classification

/* Function definitions */

//--------------------------------------VALIDATIONS----------------------------
int validate_name(const char *temp_str)// validate name function definition chackes for (not empty, no leading/trailing spaces, only alphabets/space/dot, no consecutive spaces or dots)
{
    if(strlen(temp_str)==0)// check empty name
    {
        printf(YELLOW"\nName cannot be empty.\n"RESET);
        return 0;// return 0 if name is empty
    }
    if (temp_str[0] == ' ' || temp_str[(strlen(temp_str))- 1] == ' ')// leading/trailing spaces
    {
        printf(YELLOW "\nName cannot start or end with a space.\n" RESET);
        return 0;
    }
    for(int i=0;temp_str[i]!='\0';i++)// check each character
    {
        if(!(isalpha((unsigned char)temp_str[i]) || temp_str[i]==' ' || temp_str[i]=='.'))
        {
             printf(YELLOW"\nName can only contain alphabets, spaces, and \'.\'.\n"RESET);
            return 0;
        }
    }
    for (int i = 0; temp_str[i] != '\0'; i++) // check consecutive spaces or dots
    {
        if ((temp_str[i] == ' ' && temp_str[i + 1] == ' ') ||
            (temp_str[i] == '.' && temp_str[i + 1] == '.'))
        {
            printf(YELLOW "\nName cannot contain consecutive spaces or dots.\n" RESET);
            return 0;
        }
    }
    return 1;

}
 


int validate_mobileno (const char *temp_str,AddressBook *addressbook,int skip_index)// Validate mobile number function definition checks for(10 digits, starts with 6-9, digits only, unique)
{
    if((strlen(temp_str)!=10) )// must be 10 digits
    {
        printf(YELLOW"\nMobile number must be exactly 10 digits.\n"RESET);
        return 0;
    }
    if (!(temp_str[0] >='6' && temp_str[0] <= '9'))// starting digit validation
    {
        printf(YELLOW"\nMobile number must start with 6, 7, 8, or 9.\n"RESET);
        return 0;
    }
    for(int i=0;temp_str[i]!='\0';i++)// digits only
    {
        if(!(isdigit((unsigned char)temp_str[i])))
        {
            printf(YELLOW"\nMobile number must contain only digits (0-9).\n"RESET);
            return 0;
        }
    }
    for(int i=0;i<addressbook->contact_count;i++)// check duplicates (ignore skip_index in case of edit)
    {
        if (i == skip_index) continue;
        
        if(strcmp(addressbook->contact_details[i].Mobile_number,temp_str)==0)
        {
            printf(YELLOW"\nMobile number already exists in contacts.\n"RESET);
            return -1;//-1
        }
    }
    return 1;

}



int validate_email (const char *temp_str,AddressBook *addressbook,int skip_index)//validate email function definition which checks for (format check, lowercase, only 1 '@' and '.', ends with .com/.in, unique)
{
    int at_position=-1,dot_position=-1,at_count=0,dot_count=0;
    if(strlen(temp_str)==0)// empty check
    {
        printf(YELLOW"\nMail ID cannot be empty.\n"RESET);
        return 0;
    }
    if((isdigit((unsigned char)temp_str[0]))||(temp_str[0]=='@')||(temp_str[0]=='.'))// first char check
    {
        printf(YELLOW"\nMail ID should not start with digit,special characters\n"RESET);
        return 0;
    }

    for(int i=0;temp_str[i]!='\0';i++) // scanning characters
    {
        if(temp_str[i]==' ')// no spaces 
        {
            printf(YELLOW"\nMail ID cannot contain spaces.\n"RESET);
            return 0;
        }
        if(isupper((unsigned char)temp_str[i]))// must be lowercase
        {
            printf(YELLOW"\nMail ID must be in lowercase only.\n"RESET);
            return 0;
        }
        if(temp_str[i]=='@')// record @ position
        {
            at_position=i;
            at_count++;
        }
        if(temp_str[i]=='.')// record . position
        {
            dot_position=i;
            dot_count++;
        }
        
    }
    // must have exactly one '@' and one '.', and '.' must come after '@'
    if(at_count!=1||dot_count!=1|| (dot_position<=at_position+1))
    {
        printf(YELLOW"\nEmail should have exactly one \'@\' and one \'.\' and  domain name betweeen \'@\' and \'.\'\n"RESET);
        return 0;
    }
    int len = strlen(temp_str);
    // must end with ".com" or ".in"
    if (!( (len > 4 && strcmp(temp_str + len - 4, ".com") == 0) ||(len > 3 && strcmp(temp_str + len - 3, ".in") == 0) ))
    {
        printf(YELLOW"\nMail ID must end with '.com' or '.in'\n"RESET);
        return 0;
    }
    
    for(int i=0;i<addressbook->contact_count;i++)// check duplicates
    {
        if (i == skip_index) continue;
        
        if(strcmp(addressbook->contact_details[i].Mail_ID,temp_str)==0)
        {
            printf(YELLOW"\nMail ID already exists in contacts.\n"RESET);
            return -1;// duplicate
        }
    }
    return 1;// valid

}



//---------------------------------------------SEARCH BY NAME-----------------------------------------------------------
int search_by_name(AddressBook *addressbook,char*search_name) // Search by name function definition to compare if the name is found in array of structure
{
    int count_of_occur = 0;//to keep track of count of occurance of particular name
    int freq[maxlimit];//array of indexes having same name
    
   
    for(int i = 0; i < addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Name, search_name) == 0)//search for name 
        {
            
            freq[count_of_occur++]=i; //if found adding index into array

        }
    }
    if(count_of_occur == 0) //if no occurances are found
    {
        
        return -1;
    } 
    else if(count_of_occur == 1) //if occurances is there only once
    {
        
        return freq[0];// index 
    } 
    else 
    {
        //printing the details of the contact found
        printf(YELLOW"Multiple contacts found with the name %s\n" RESET,search_name);
        printf("-------------------------------------------------------------------------------\n");
        printf("| %-3s | %-20s | %-12s | %-25s |\n", 
            "No", "Name", "Phone", "Email");

        printf("-------------------------------------------------------------------------------\n");
        for (int i = 0; i < count_of_occur; i++) 
        {
            printf("| %-3d | %-20s | %-12s | %-25s |\n",
                i + 1,
                addressbook->contact_details[freq[i]].Name,
                addressbook->contact_details[freq[i]].Mobile_number,
                addressbook->contact_details[freq[i]].Mail_ID);
        }
        printf("-------------------------------------------------------------------------------\n");
        while(1)//loop for submenu to iterate until user gives a valid input
        {
        
            
            printf("+--------------------------------------+\n");
            printf("|          Search again by             |\n");
            printf("+--------------------------------------+\n");
            printf("|  1. Mobile Number                    |\n");
            printf("|  2. Mail ID                          |\n");
            printf("|  3. Exit Search                      |\n");
            printf("+--------------------------------------+\n");

            printf("Enter the option: ");

            int val;//to store the value of  index
            int choice;//for nested menu
            char sec_search[35];//to enter email or mobno to search again among the common names
            scanf("%d", &choice);
            switch(choice)
            {
                case 1:
                    printf("Enter Mobile number: ");
                    scanf(" %[^\n]", sec_search);
                    for(int i=0;i<count_of_occur;i++)//iterating throught out my freq array to find out which mobile number is matching with the entered mobile number
                    {
                        val=freq[i];
                        if(strcmp(addressbook->contact_details[val].Mobile_number, sec_search) == 0) 
                        {
                            return val;//if found return index
                        }

                    }
                    printf(YELLOW"No match found with this Mobile number. Try again.\n"RESET);
                    break;//if not found again loops back to sub search menu 
                case 2:
                    printf("Enter Email ID: ");
                    scanf(" %[^\n]", sec_search);
                    for(int i=0;i<count_of_occur;i++)//iterating throught out my freq array to find out which mail_ID is matching with the mailID
                    {
                        val=freq[i];
                        if(strcmp(addressbook->contact_details[val].Mail_ID, sec_search) == 0) 
                        {
                            return val;//if found return index
                        }

                    }
                    printf(YELLOW"No match found with this Mail ID. Try again.\n"RESET);
                    break;//if notfound again loops back to sub search menu 
                case 3:
                    return -2;//to go to main search menu 
                default:
                    printf(YELLOW"Invalid option! Try again.\n"RESET); //again goes back to sub search menu
            }
        }
    }
}


int search_by_name_for_search(AddressBook *addressbook,char*search_name)//this function definition is for search for name which i have used only for search_contacts
{
    int count_of_occur = 0;//to keep track of count of occurance of particular name
    int freq[maxlimit];//array of indexes having same name
    
   
    for(int i = 0; i < addressbook->contact_count; i++)
    {//
    
        if(strcmp(addressbook->contact_details[i].Name, search_name) == 0)//search for name
        {
            
            freq[count_of_occur++]=i;//if found adding index into array

        }
    }//

    if(count_of_occur == 0) //if no occurances
    {
        
        return -1; // if not found
    } 
    //if found then prints the details of the particular contact
    printf("-------------------------------------------------------------------------------\n");
    printf("| %-3s | %-20s | %-12s | %-25s |\n", 
           "No", "Name", "Phone", "Email");

    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < count_of_occur; i++) 
    {
        printf("| %-3d | %-20s | %-12s | %-25s |\n",
               i + 1,
               addressbook->contact_details[freq[i]].Name,
               addressbook->contact_details[freq[i]].Mobile_number,
               addressbook->contact_details[freq[i]].Mail_ID);
    }
    printf("-------------------------------------------------------------------------------\n");
    return 1;
}


//----------------SEARCH BY MOBNO---------------------------------
int search_by_mobile_no(AddressBook *addressbook,char*search_number)//search_by_mob_no function definition to search for mobilenumber matching
{
    
    for(int i = 0; i < addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Mobile_number, search_number) == 0)// comparing the entered mobile number through out the contact_count to check if its matching
        {
            
            return i;//if matching return index
        }
    }

    //printf(YELLOW"No contact found with given Mobile number.\n"RESET);
    return -1;//if not found return -1
}



//----------------SEARCH BY EMAIL---------------------------------
int search_by_email(AddressBook *addressbook,char *search_mail)//search_by_email function definition to search for mailid matching
{

    for(int i = 0; i < addressbook->contact_count; i++)
    {
        if(strcmp(addressbook->contact_details[i].Mail_ID,search_mail ) == 0)// comparing the entered mailid through out the contact_count to check if its matching
        {
             return i;//if matching return index
        }
    }
    
    return -1;//if not found return -1
}


//--------------------------CREATE CONTACT-----------------------------------------------
int create_contact(AddressBook *addressbook)//create contact function definition 
{
    
    //if filled
    if(addressbook->contact_count >= maxlimit)// checking if  maxlimit is reached or not
    {
        printf(YELLOW"OOPS! Address book is full, can't add more details\n"RESET);//error message
        return 0; 
    }

    char temp_str[100];//character array to store details entered by user

   
    while(1)//loop to enter until valid name is given
    {
        printf("Enter the Name : ");
        scanf(" %[^\n]", temp_str);//scanning input from user-name

        if(validate_name(temp_str))//checking it is is valid by calling validate_name function
        {
            strcpy(addressbook->contact_details[addressbook->contact_count].Name, temp_str);//if vaild copying to name in structure
            break;//exists from loop
        }
        else
        {
            printf(YELLOW"Invalid Name Format! Please try again.\n"RESET);//if not valid error message gets displayed and loops back to scanning name 
        }
    }

    
    while(1)//loop to enter until valid mobilenumber is given
    {
        printf("Enter the Mobile Number : ");
        scanf(" %[^\n]", temp_str);//scanning input from user-mobilenumber

        int result = validate_mobileno(temp_str, addressbook,-1);//checking it is  valid by calling validate_mobileno function
        if(result == 1)   // valid
        {
            strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, temp_str);//if vaild copying to name in structure
            break;//exists from loop
        }
        else if(result == 0)  // invalid format so ask again to enter
        {
            printf(YELLOW"Invalid Mobile Number Format! Please try again.\n"RESET);//message to display saying that it is invalid format
        }
        else if(result == -1) // duplicate to stop immediately
        {
            
            //return 0;   // failed
            printf("Try giving another number \n");//loops until correct number is given
        }
    }

    // ---- Email ----
    while(1)//loop to enter until valid MailID is given
    {
        printf("Enter the Mail ID : ");
        scanf(" %[^\n]", temp_str);//scanning input from user-MailID
        int result = validate_email(temp_str, addressbook,-1);//checking it is  valid by calling validate_email function
        if(result == 1)   // valid
        {
            strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, temp_str);//if vaild copying to name in structure
            break;//exists from loop
        }
        else if(result == 0)  // invalid format so ask again to enter
        {
            printf(YELLOW"Invalid Mail ID Format! Please try again.\n"RESET);//message to display saying that it is invalid format
        }
        else if(result == -1) // duplicate  stop immediately
        {
            
            //return 0;   // failed
            printf("Try giving another Mail ID ");//loops until correct Mail is given
        }
    }

    // ---- Successfully saved ----
    (addressbook->contact_count)++;//increment the count
    return 1;  // since contact is saved it returns 1 means success
}


//-----------------------------CONTACT SEARCH-----------------------------------
int search_contacts(AddressBook *addressbook)
{
    int option ;//to scann the option user enters
    int result;// to store the value obtained after calling search contact fumction
    scanf("%d",&option);
    
    
    switch(option)
    {
    
            case 1:
                printf("Enter the Name: ");
                char search_name[35];// scanning name from user
                scanf(" %[^\n]",search_name);
                result = search_by_name_for_search(addressbook, search_name);// calling search_by name for search function
                if (result == 1)
                {
                    
                    return 1;//success--found case
                }
                else
                {
                    printf(YELLOW"No contact found with the given Name.\n"RESET);
                    return 0;//fail--not found case
                }

            case 2:
                printf("Enter the Mobile Number: ");
                char search_number[35];
                scanf(" %[^\n]",search_number);// scanning number from user
                result=search_by_mobile_no(addressbook,search_number);//calling searchby mobile number and storing the output
                if(result>=0)//result is index sochecking if its greater than or equal to 0 which means a valid one
                {
                    printf("Contact Found:\n");
                    printf("-------------------------------------------------------------------------------\n");
                    printf("| %-3s | %-20s | %-12s | %-25s |\n", 
                        "No", "Name", "Phone", "Email");

                    printf("-------------------------------------------------------------------------------\n");
                    printf("| %-3d | %-20s | %-12s | %-25s |\n",
                    1,
                    addressbook->contact_details[result].Name,
                    addressbook->contact_details[result].Mobile_number,
                    addressbook->contact_details[result].Mail_ID);
                    printf("-------------------------------------------------------------------------------\n");
                    return 1; 

                }
                printf(YELLOW"No contact found with the given Mobile number.\n"RESET);
                return 0;//fail case
            case 3:
                printf("Enter the mail_ID: ");
                char search_mail[35];//// scanning mail from user
                scanf(" %[^\n]",search_mail);
                result=search_by_email(addressbook,search_mail);//calling searchbyemail function and storing the index obtained in resultvariable
                if(result>=0)//if found 
                {
                    printf("Contact Found:\n");
                    printf("-------------------------------------------------------------------------------\n");
                    printf("| %-3s | %-20s | %-12s | %-25s |\n", 
                        "No", "Name", "Phone", "Email");

                    printf("-------------------------------------------------------------------------------\n");
                    printf("| %-3d | %-20s | %-12s | %-25s |\n",
                    1,
                    addressbook->contact_details[result].Name,
                    addressbook->contact_details[result].Mobile_number,
                    addressbook->contact_details[result].Mail_ID);
                    printf("-------------------------------------------------------------------------------\n");
                    return 1; 

                }
                printf(YELLOW"No contact found with the given Mail ID.\n"RESET);
                return 0;//if not found
            case 4:
                return -2;//exiting search menu
            default:
                printf(YELLOW"Invalid option ! Please try again.\n"RESET);//invalidoption is choosen
                return -3;
            
         
                


    }

     
}


//----------------------------EDIT CONTACT--------------------------------------------------
int edit_contact(AddressBook *addressbook)//edit contact function definition
{
    int result;
    int option;
    scanf("%d", &option);

    switch(option) {
        case 1:
            printf("Enter the name : ");
            char name_edit[35];
            scanf(" %[^\n]",name_edit);//scanning name from user
            
            result = search_by_name(addressbook,name_edit);//calling search_by_name function to search if entered name is existing or not in the structure
            break;
        case 2:
            printf("Enter the Mobile number : ");
            char num_edit[35];
            scanf(" %[^\n]",num_edit);//scanning number from the user
            result = search_by_mobile_no(addressbook,num_edit);//calling search_by_name function to search if enterednumber is existing or not in the structure
            break;
        case 3:
            printf("Enter the Mail ID : ");
            char mail_edit[35];
            scanf(" %[^\n]",mail_edit);//scanning mail from user 
            result = search_by_email(addressbook,mail_edit);//calling search_by_email function to search if enterednumber is existing or not in the structure
            break;   
        case 4:
            //printf("Exiting edit..\n");
            return -2;//to exit from search menu --goes to main menu
        default:
            printf(YELLOW"Invalid option ! Please try again.\n"RESET);
            return -3;// to loop back to search menu if option other than 1,2,3,4 are entered 
    }

    if(result == -1) //if -1 then is returned from functions then no matching contacts is found 
    {
        printf(YELLOW"No matching contact found.\n"RESET);//displays error message
        return 0;
    }
    //|| result==-3
    else if (result == -2 ) { // if exited this msg gets displayed and again shows edit contact menu
    printf("-----------------------------\n");
    printf(BLUE"Exit search menu\n"RESET);
    printf("-----------------------------\n");
    return -3;  
    }


        //printing details of contact found
        printf("\nContact Found:\n");
        printf("-------------------------------------------------------------------------------\n");
        printf("| %-3s | %-20s | %-12s | %-25s |\n","No", "Name", "Phone", "Email");
        printf("-------------------------------------------------------------------------------\n");
        printf("| %-3d | %-20s | %-12s | %-25s |\n",1,addressbook->contact_details[result].Name,addressbook->contact_details[result].Mobile_number,
        addressbook->contact_details[result].Mail_ID);
        printf("-------------------------------------------------------------------------------\n");
         //displaying edit menu and loops until a valid input is fetched
        while(1)
        {
            printf("+--------------------------------------+\n");
            printf("|             Edit Menu                |\n");
            printf("+--------------------------------------+\n");
            printf("|  1. Edit Name                        |\n");
            printf("|  2. Edit Mobile                      |\n");
            printf("|  3. Edit Email                       |\n");
            printf("|  4. Edit All Details                 |\n");
            printf("|  5. Exit Edit                        |\n");
            printf("+--------------------------------------+\n");

            printf("Enter your choice: ");
            scanf("%d", &option);//scanning option

            switch(option)
            {
                case 1: 
                {
                    char temp_name[50];
                    while(1) {
                        printf("Enter new Name: ");
                        scanf(" %[^\n]", temp_name);//scanning name
                        if(validate_name(temp_name)) //validating name through while loop until a valid name is given 
                        {
                            strcpy(addressbook->contact_details[result].Name, temp_name);//updating it to structure
                            printf(GREEN"Name updated successfully!\n"RESET);
                            break;
                        }
                    }
                    return 1;

                }
                
            
                case 2: 
                {
                    char temp_num[50];
                    while (1) 
                    {
                        printf("Enter new Mobile: ");
                        scanf("%s", temp_num);//scanning number
                        int val = validate_mobileno(temp_num, addressbook, result);//validating mobileno through while loop until a valid number is given 
                        if(val == 1) 
                        {
                            strcpy(addressbook->contact_details[result].Mobile_number, temp_num);//updating it to structure
                            printf(GREEN"Mobile number updated successfully!\n"RESET);//Success message
                            break;
                        }
                        else 
                        {
                            //printf(YELLOW"Mobile Number already exists. Enter again.\n"RESET);
                            continue;
                        }
                        
                    }
                    return 1;//returning 1 indicating success
                }
            case 3: 
            {
                char temp_email[50];
                while(1) {
                    printf("Enter new Email: ");
                    scanf(" %[^\n]", temp_email);//scanning email
                    //validating mail_ID through while loop until a valid number is given 
                    int val = validate_email(temp_email, addressbook, result);
                    if(val == 1) 
                    {
                        strcpy(addressbook->contact_details[result].Mail_ID, temp_email);//updating it to structure
                        printf(GREEN"Mail ID updated successfully!\n"RESET);//success message
                        break;
                    }
                    
                }
                return 1;//returning 1 indicating success
            }
            case 4:
            {
                char temp_name[50], temp_mobile[15], temp_email[50];

                while(1) //all details edit 
                {
                    printf("Enter new Name: ");
                    scanf(" %[^\n]", temp_name);//scanning name
                    if(validate_name(temp_name)) //validating name through while loop until a valid name is given
                    break;
                }

                while(1) {
                    printf("Enter new Mobile number: ");
                    scanf(" %[^\n]", temp_mobile);//scanning number
                    int val = validate_mobileno(temp_mobile, addressbook, result);//validating mobileno through while loop until a valid number is given
                    if(val == 1) //unless it is valid the loop goes on
                    break;
                    
                }

                while(1) {
                    printf("Enter new Email: ");
                    scanf(" %[^\n]", temp_email);//scanning email
                    int val = validate_email(temp_email, addressbook, result);//validating email through while loop until a valid mail is given
                    if(val == 1) //unless it is valid the loop goes on
                    break;
                    
                }
                //updating details in structure
                strcpy(addressbook->contact_details[result].Name, temp_name);
                strcpy(addressbook->contact_details[result].Mobile_number, temp_mobile);
                strcpy(addressbook->contact_details[result].Mail_ID, temp_email);
                printf(GREEN"All details updated successfully!\n"RESET);
                return 1;


            }
            case 5:
                return -3;//exit from current menu(sud edit menu) 
            default:
                printf(YELLOW"Invalid option.Please try again \n"RESET);//if invalid option is choosed it loops again
                continue;
        }
    }
}



//-----------------------------LIST CONTACTS-------------------------------------------------------------------------------
void list_contacts(AddressBook *addressbook)//defining list_contacts function to list contacts in ascending order(A-Z)
{
    if(addressbook->contact_count == 0)//if no contacts are there 
    {
        printf(YELLOW"No contacts found to display.\n"RESET);//error message
        return;
    }
    //bubble sort to arrange in (A-Z)order
    for(int i=0;i<addressbook->contact_count-1;i++)//run a loop until count-1 
    {
        for(int j=i+1;j<addressbook->contact_count;j++)//loop from i+1 to count
        {
            if(strcasecmp(addressbook->contact_details[i].Name,addressbook->contact_details[j].Name)>0)// comparing i and i+1 elements
            {
                Contacts temp=addressbook->contact_details[i];//created a temporary variable of type Contacts(which is our structure)
                addressbook->contact_details[i]=addressbook->contact_details[j];//swaping
                addressbook->contact_details[j]=temp;//swaping
            }
        }  
    }
    //printing
    printf("+-----+----------------------+-----------------+---------------------------+\n");
    printf("| No  | Name                 | Mobile Number   | Email                     |\n");
    printf("+-----+----------------------+-----------------+---------------------------+\n");

    for (int i = 0; i < addressbook->contact_count; i++) 
    {
        printf("| %-3d | %-20s | %-15s | %-25s |\n",
            i + 1,
            addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);
    }

    printf("+-----+----------------------+-----------------+---------------------------+\n");

}

//----------------------------------DELETE CONTACT-------------------------------------------------------------
int delete_contact(AddressBook *addressbook)//delete_contacts definition 
{
    int result;
    int option;
    scanf("%d", &option);//scanning the option
    switch(option)
    {
            case 1:
            
            printf("Enter the name :");
            char del_name[35];//scanning name we want to delete
            scanf(" %[^\n]",del_name);
            result = search_by_name(addressbook,del_name);//searching for name
            break;
            
            case 2:
            
                printf("Enter the Mobile Number :");
                char del_num[35];//scanning number which we want to delete
                scanf(" %[^\n]",del_num);
                result = search_by_mobile_no(addressbook,del_num);//searching for number 
                break;
            
            case 3:
            
                printf("Enter the Mail ID  :");
                char del_mail[35];//scanning for mail that we want to delete
                scanf(" %[^\n]",del_mail);
                result = search_by_email(addressbook,del_mail);//searching for mail
                break;
            
            case 4:
            
                //printf("Exiting delete menu\n");
                return -2;//exiting the delete menu
            
            default:
                printf(YELLOW"Invalid option ! Please try again.\n"RESET);// invalid option so the delete menu will come again
                return -3;
    }
    

    if(result == -1)//if not found
    {
        //printf("No matching contact found.\n");
        printf(YELLOW"No matching contact found.\n"RESET);
           
        return 0;
    }
    else if (result == -2)//exit search menu
    {
        printf("-----------------------------\n");
        printf(BLUE"Exit search menu\n"RESET);
        printf("-----------------------------\n");
        return -3;  
    }
    //displaying details of contact we are deleting
    printf("Deleting Contact:\n");
    printf("+----------------------+---------------------+---------------------------+\n");
    printf("| %-20s | %-19s | %-25s |\n", "Name", "Mobile Number", "Mail ID");
    printf("+----------------------+---------------------+---------------------------+\n");
    printf("| %-20s | %-19s | %-25s |\n",
        addressbook->contact_details[result].Name,
        addressbook->contact_details[result].Mobile_number,
        addressbook->contact_details[result].Mail_ID);
    printf("+----------------------+---------------------+---------------------------+\n");
    //a confirmation ask to user to enter 
    char confirm;//y/n
    printf(MAGENTA"\nDo you really want to delete this contact? (Y/N): "RESET);
    scanf(" %c", &confirm);
    if(confirm == 'y' || confirm == 'Y')
    {
        // Shift contacts if y is choosen
        for(int i = result; i < addressbook->contact_count - 1; i++)
        {
            addressbook->contact_details[i] = addressbook->contact_details[i+1];
        }
        addressbook->contact_count--;//decreasing count by 1
        return 1; // success
    }
    else
    {
        return -1; // deletion cancelled
    }
}


// int save_contacts(AddressBook *addressbook)
// {
//     return 0;
// }
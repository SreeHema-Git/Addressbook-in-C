#include "contact.h"
#include<stdio.h>
void load_contacts(AddressBook *addressbook)
{
    FILE *fptr =fopen("contact.txt","r");// open file in read mode the offset is read through file pointer
    if(fptr==NULL)// check if file open failed
    {
        printf(RED"Error: File not found\n"RESET);//Validation message
        return;
    }
    fscanf(fptr,"#%d\n", &addressbook->contact_count);// reading contact_count from file and storing in AddressBook structure contact_count 
    for(int i=0;i<(addressbook->contact_count);i++)
    {
        // read each contact safely using ',' as delimiter and '\n' to identify end of the line while leads to next contact details
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
            
    }
    if (addressbook->contact_count >= maxlimit)// given maxlimt macro in contact.h so once the limit reached this error message gets displayed.
    { 
        printf("Reached maximum contacts limit!\n");
        return;
    }
    fclose(fptr);// close file


}
void save_contacts(AddressBook *addressbook)
{
    FILE *fptr =fopen("contact.txt","w");// open file in write mode
    if(fptr==NULL)// check if file open failed
    {
        printf(RED"Error: File not found\n"RESET);//Validation message
        return;
    }
    fprintf(fptr,"#%d\n",addressbook->contact_count);// write total contact_count to file
    for(int i=0;i<(addressbook->contact_count);i++)
    {
        // save each contact safely using ',' as delimiter and '\n' to identify end of the line while leads to next contact details
        fprintf(fptr,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        
    }
    if (addressbook->contact_count >= maxlimit)// given maxlimt macro in contact.h so once the limit reached this error message gets displayed.
    {
        printf("Reached maximum contacts limit!\n");
    }

    fclose(fptr);// close file


}
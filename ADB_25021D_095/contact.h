#ifndef CONTACT_H//These prevent multiple inclusions of the same header file.
//If this file is included in multiple .c files, header guards ensure it’s compiled only once.
#define CONTACT_H//Header guard: prevents this header being included multiple times (which would cause duplicate type/function declarations during compilation).
#define maxlimit 100 // macro for maximum number of contacts that can be stored

// Color codes macros 
//hese are ANSI escape codes used for coloring text in the terminal.
//Each one is a string literal that starts with the escape sequence \033 (that’s the ASCII code for the Escape character, written as ESC), followed by a set of control codes that tell the terminal to change the color of text output.
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"

//Structure  Contact_data declaration which is initialised as Contacts(aliased) to represent single contact
typedef struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];
} Contacts;
// Structure representing the entire address book (aliased as AddressBook)

typedef struct AddressBook_Data
{
    Contacts contact_details[maxlimit];// array of contacts
    int contact_count;// number of contacts currently stored
} AddressBook;

/* Function declarations */
//void init_intitalization(AddressBook *);
// Adds a new contact to the address book
int create_contact(AddressBook *addressbook);

// Displays all contacts in tabular format
void list_contacts(AddressBook *addressbook);

// Searches for contacts by name, phone, or email
int search_contacts(AddressBook *addressbook);

// Edits an existing contact's details
int edit_contact(AddressBook *);

// Deletes a contact from the address book
int delete_contact(AddressBook *);
// int save_contacts(AddressBook *);

int search_by_name_for_search(AddressBook *addressbook,char*search_name);//function to search name and print exclusively used for only search contacts
int search_by_name(AddressBook *addressbook,char *search_name);//funtion to search by name
int search_by_mobile_no(AddressBook *addressbook,char *search_name);//funtion to search by mobile_no
int search_by_email(AddressBook *addressbook ,char *search_name);//funtion to search by email

// Validates that name  checks for format
int validate_name(const char *temp_str);

// Validates mobile number (checks format and prevents duplicates)
int validate_mobileno (const char *temp_str,AddressBook *addressbook,int skip_index);

// Validates mailID  (checks format and prevents duplicates)
int validate_email (const char *temp_str,AddressBook *addressbook,int skip_index);


// Loads contacts from "contact.txt"
void load_contacts(AddressBook *addressbook);

// Saves all contacts to "contact.txt"
void save_contacts(AddressBook *addressbook);

#endif // CONTACT_H CLOSES THE HEADER GUARD
       
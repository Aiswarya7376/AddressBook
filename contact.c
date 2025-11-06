#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
//function to list all contacts in a table
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    // run a loop for contact count
    
    int contactCount = addressBook->contactCount;//get total contacts

    if (contactCount == 0)//if no contacts are available
    {
        printf("\n No contacts available.\n");
        return;
    }
    //code for table
    printf("____________________________________________________________________________ \n");
    printf("                               CONTACT LIST                                  \n");
    printf("____________________________________________________________________________ \n");
    printf(" No │ Name                       │ Phone          | Email                   \n");
    printf("____|____________________________|________________|________________________ \n");
    //loop through all contacts and print in a table
    for (int i = 0; i < contactCount; i++)
    {
        printf(" %-2d │ %-26s │ %-14s │ %-22s \n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("____|____________________________|________________|_________________________\n");
    
}


//function to initialise
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
    /*initialize(&addressbook)
    loadcontact(&addressbook)
    void load_contact(addressbook *addressbook)
    FILE *fp=fopen("contact.txt",'r')
    fscanf(fp,"%d\n",&Addressbook->contactcount)
    fscanf("%[^,],%[^,],%[^\n]",Addressbook->contactcount[i].name.phone number.email)
    fclose(fp)*/
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
    /*void save_contact(addressbook *addressbook)
    file *fp=fopen("contact.txt","w")
    fprintf(fp,"%d\n",addressbook->contactcount)
    run a loop
    fprintf("%s %s %s \n",addressbook->contactcount[i],name,phonenumber,email)
    fclose(fp)*/
}

//function to add a new contact
void createContact(AddressBook *addressBook)

	/* Define the logic to create a Contacts 
    name->[lowercase,uppercase,...space]
    phone->[uppercase mustnot present]
    email->[uppercase mustnot present,@gmail.com need to present]*/
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    Contact newContact;//temporary variable for new contact
    //Read details from the user
    printf("\n--- Add New Contact ---\n");
    printf("Enter name  : ");
    scanf(" %[^\n]", newContact.name);
    printf("Enter phone : ");
    scanf(" %[^\n]", newContact.phone);
    printf("Enter email : ");
    scanf(" %[^\n]", newContact.email);

    // Add the new contact to the address book
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;

    printf("\nContact added successfully!\n");
}
 


//function to search for a contact by name,phone or email
void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */ 
    //get choice to 0
    //read input
    //int flag=0;
    //run a loop to contact count
    //strcmp(name,addressbook->contact[0]name)
    int choice;
    char searchInput[50];
    int found = 0;
    //if no contact found
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to search.\n");
        return;
    }
    //display search options
    printf("\n--- Search Contact ---\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline from input buffer
    //get search keyword based on users choice
    switch (choice)
    {
        case 1:
            printf("Enter name to search: ");
            scanf(" %[^\n]", searchInput);
            break;
        case 2:
        printf("Enter phone number to search: ");
            scanf(" %[^\n]", searchInput);
            break;
        case 3:
            printf("Enter email to search: ");
            scanf(" %[^\n]", searchInput);
            break;
        default:
            printf("Invalid choice!\n");
            return;
    } 
    printf("\n--- Search Results ---\n");
    //loop through contacts to find a match
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 && strcasecmp(addressBook->contacts[i].name, searchInput) == 0) ||
            (choice == 2 && strcmp(addressBook->contacts[i].phone, searchInput) == 0) ||
            (choice == 3 && strcasecmp(addressBook->contacts[i].email, searchInput) == 0))
        {
            //display contact details if found
            printf("\nContact found!\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            found = 1;
            // Remove break if you want to find *all* matches
            break;
        }
    }
    //if no match found
if (!found)
    {
        printf("\nNo matching contact found.\n");
    }
}
//function to edit contact

void editContact(AddressBook *addressBook)

	/* Define the logic for Editcontact 
    What needs to edit
    name,phone or email
    get choice 1-name
    getchar()
    namesearch name then edit the name
    using strcpy(addressbook->contacts[i]name)to replace*/
    
{
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to edit.\n");
        return;
    }

    int choice;
    char searchTerm[50];
    int found = 0;
    //choose which field to search before editng
    printf("Edit by:\n1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    printf("Enter the value to search for editing: ");
    fgets(searchTerm, sizeof(searchTerm), stdin);
    searchTerm[strcspn(searchTerm, "\n")] = '\0'; // remove newline
    //loop to find matching contact
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;
        //compare based on selected option
        if (choice == 1 && strcmp(addressBook->contacts[i].name, searchTerm) == 0)
            match = 1;
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, searchTerm) == 0)
            match = 1;
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, searchTerm) == 0)
            match = 1;
        //if match found,allow editing
        if (match)
        {
            found = 1;
            printf("\nContact found:\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            printf("\nWhat do you want to edit?\n");
            printf("1. Name\n2. Phone\n3. Email\nEnter choice: ");
            int editChoice;
            scanf("%d", &editChoice);
            getchar(); // clear newline
            //modify selected field
            switch (editChoice)
            {
                case 1:
                    printf("Enter new name: ");
                    fgets(addressBook->contacts[i].name, sizeof(addressBook->contacts[i].name), stdin);
                    addressBook->contacts[i].name[strcspn(addressBook->contacts[i].name, "\n")] = '\0';
                    break;
                case 2:
                    printf("Enter new phone: ");
                    fgets(addressBook->contacts[i].phone, sizeof(addressBook->contacts[i].phone), stdin);
                    addressBook->contacts[i].phone[strcspn(addressBook->contacts[i].phone, "\n")] = '\0';
                    break;
                case 3:
                    printf("Enter new email: ");
                    fgets(addressBook->contacts[i].email, sizeof(addressBook->contacts[i].email), stdin);
                    addressBook->contacts[i].email[strcspn(addressBook->contacts[i].email, "\n")] = '\0';
                    break;
                default:
                    printf("Invalid choice!\n");
                    return;
            }

            printf("\nContact updated successfully!\n");
            return;
        }
    }
    //if no matching contact found
    if (!found)
    {
        printf("Contact not found.\n");
    }
}

    

//function to delete a contact by name ,phone,or email
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact
    run a loop to search the contact
    i=1
    run a loopfor shifting
    j=1,until contact count
    addressbook->contacts[j]=addressbook->contacts[j+1]*/
    if (addressBook->contactCount == 0) {
        printf("No contacts to delete.\n");
        return;
    }

    int choice;
    char searchTerm[50];
    int found = 0;
    //choose deletion method
    printf("Delete by:\n1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    printf("Enter the value to delete: ");
    fgets(searchTerm, sizeof(searchTerm), stdin);
    searchTerm[strcspn(searchTerm, "\n")] = '\0'; // remove newline
    //loop through all contacts to find a match
    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        //match based on users choice
         if (choice == 1 && strcmp(addressBook->contacts[i].name, searchTerm) == 0)
            match = 1;
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, searchTerm) == 0)
            match = 1;
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, searchTerm) == 0)
            match = 1;
        //if found,delete contact by shifting next elements left
        if (match) {
            found = 1;
            // Shift contacts left to fill the gap
            for (int j = i; j < addressBook->contactCount - 1; j++) {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully!\n");
            break; // remove only one contact
        }
    }
    //if no match found
    if (!found) {
        printf("Contact not found.\n");
    }
}

    

    
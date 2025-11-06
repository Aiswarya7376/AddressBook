#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// Save all contacts to file
void saveContactsToFile(AddressBook *addressBook)
{
    //open file in write mode
    FILE *fp = fopen("contacts.txt", "w");
    if (fp == NULL)
    {
        printf("Error opening file for writing!\n");
        return;
    }
    //write the total number of contacts first
    fprintf(fp, "%d\n", addressBook->contactCount);
    //loop to write each contact in format like:name,phone,email
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    //close file 
    fclose(fp);
    printf("\nContacts saved successfully!\n");
}

// Load contacts from file
void loadContactsFromFile(AddressBook *addressBook)
{
    //open file in a read mode
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL)
    {
        //if file doesnt exist,start with empty list
        printf("No saved contacts found. Starting with an empty address book.\n");
        addressBook->contactCount = 0;
        return;
    }
    //read total number of contacts
    fscanf(fp, "%d\n", &addressBook->contactCount);
    //read each element in the format
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    //close file after reading
    fclose(fp);
    printf("%d contact(s) loaded successfully from file!\n", addressBook->contactCount);
}


  






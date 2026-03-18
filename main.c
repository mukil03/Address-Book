/*
Name  : MUKILAN K
Start Date : 15-9-2025
End Date: 24-09-2025

Description:

=> Create Contact is used to add a new contact with name, phone number, and email.
=> validation is done every name,phone and email. 
=> List Contactsis used to display all saved contacts, sorting is used by name, phone and email.
=> Search function to search by name, phone, or email.
=> Edit the Contact name, phone, or email of an existing contact.
=> Delete contact from the address book.
=> Checks for duplicate or invalid name, phone, and email.
=> Save all contacts to a file and exit the program.
=> Data will be saved in csv file.
*/
#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); 

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5: {
                int sortchoice;
                printf("1. Name\n"); 
                printf("2. Phone\n"); 
                printf("3. Email\n"); 
                printf("4. Print all\n"); 
                printf("Enter your choice: ");
                scanf("%d", &sortchoice);
                listContacts(&addressBook, sortchoice);
                break;
            }
            case 6:
                printf("Saving contacts...\n");
                saveContactsToFile(&addressBook);
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
    return 0;
}

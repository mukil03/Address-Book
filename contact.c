#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    if(sortCriteria > 4 || sortCriteria <=0)
            {
                printf("invalid choise");
                return;
            }

    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            int cmp = 0;
            if (sortCriteria == 1)
                cmp = strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
            else if (sortCriteria == 2)
                cmp = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
            else if (sortCriteria == 3)
                cmp = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);

            if (cmp > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
    int k=0;
        printf("%-15s%-30s%-30s%-30s\n", "No", "Name", "Phone", "Email");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%-15d%-30s%-30s%-30s\n", k=k+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }

}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);  // Add this line
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    Contact new;
    printf("NAME : ");
    scanf(" %[^\n]", new.name);
    int ret = valid_name(new.name,addressBook);
    if(ret == 0)
    {
        printf("Invalid or duplicate data");
        return;
    }
    printf("NUMBER : ");
    scanf(" %[^\n]", new.phone);
    int retu = valid_phone(new.phone,addressBook);
    if(retu == 0)
    {
        printf("Invalid or duplicate data");
        return;
    }
    printf("EMAIL ID : ");
    scanf(" %[^\n]", new.email);
    int retur = valid_email(new.email,addressBook);
    if(retur == 0)
    {
        printf("Invalid or duplicate data");
        return;
    }
    addressBook->contacts[addressBook->contactCount] = new;
    addressBook->contactCount++;
    printf("contact add sucessfully");
}

void searchContact(AddressBook *addressBook)
{
    char name[50];
    char phone[10];
    char email[20];
    printf("1.Search by name\n2.Search by number\n3.Search by email\n");
    int choice;
    printf("Enter your choice:");
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
        printf("Enter the name to be searched:");
        scanf(" %[^\n]", name);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            Contact *check = &addressBook->contacts[i];
            if (strcmp(name, check->name) == 0)
            {
                printf("%s\n", check->name);
                printf("%s\n", check->phone);
                printf("%s\n", check->email);
                return;
            }
        }
        break;
    case 2:
        printf("Enter the number to be search: ");
        scanf(" %[^\n]", phone);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            Contact *check = &addressBook->contacts[i];
            if (strcmp(phone, check->phone) == 0)
            {
                printf("%s", check->name);
                printf("%s", check->phone);
                printf("%s", check->email);
                return;
            }
        }
        break;
    case 3:
        printf("Enter the email to be searched:");
        scanf(" %[^\n]", email);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            Contact *check = &addressBook->contacts[i];
            if (strcmp(email, check->email) == 0)
            {
                printf("%s", check->name);
                printf("%s", check->phone);
                printf("%s", check->email);
                return;
            }
        }
    default:
    printf("invalid choice");
    return;
    }
    printf("contact not found!\n");
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    char newname[50];
    char keyword[50];
    printf("Enter  the contact of name or phone and email : ");
    scanf(" %[^\n]", keyword);
    for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, keyword ) == 0 ||
                strcmp(addressBook->contacts[i].phone, keyword ) == 0||
                strcmp(addressBook->contacts[i].email, keyword ) == 0)
            {
                printf("Founded -> %s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
        }
    
    printf("what want to edit\n");
    printf("1. name\n");
    printf("2. phone\n");
    printf("3. email\n");
    int choice;
    printf("Enter your choice : ");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, keyword ) == 0 ||
                strcmp(addressBook->contacts[i].phone, keyword ) == 0||
                strcmp(addressBook->contacts[i].email, keyword ) == 0)
            {
                printf("edit name : ");
                scanf(" %[^\n]", newname);
                int retur = valid_name(newname,addressBook);
                if(retur == 0)
              {
                printf("Invalid or duplicate data");
                return;
              }
                strcpy(addressBook->contacts[i].name,newname);
                printf("Edited sucessfully");
                return;            
            }
            
        }
        break;
        case 2:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, keyword ) == 0 ||
                strcmp(addressBook->contacts[i].phone, keyword ) == 0||
                strcmp(addressBook->contacts[i].email, keyword ) == 0)
            {
                printf("edit number : ");
                scanf(" %[^\n]", newname);
                int retu = valid_phone(newname,addressBook);
                if(retu == 0)
                {
                   printf("Invalid or duplicate data");
                   return;
                }
                strcpy(addressBook->contacts[i].phone,newname);
                printf("Edited sucessfully");
                return;            
            }
            
        }
        break;
        case 3:
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, keyword ) == 0 ||
                strcmp(addressBook->contacts[i].phone, keyword ) == 0||
                strcmp(addressBook->contacts[i].email, keyword ) == 0)
            {
                printf("edit email : ");
                scanf(" %[^\n]", newname);
                int retur = valid_email(newname,addressBook);
                if(retur == 0)
                 {
                    printf("Invalid or duplicate data");
                    return;
                 }
                strcpy(addressBook->contacts[i].email,newname);
                printf("Edited sucessfully");
                return;            
            }
            
        }
        break;
        default:
        printf("invalid choice!");
        return;
    }
    printf("not found!");
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    char name[50];
    printf("which contact you want to delete : ");
    scanf(" %[^\n]", name);
    for(int i=0;i < addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0||
        strcmp(addressBook->contacts[i].phone,name)==0||
        strcmp(addressBook->contacts[i].email,name)==0)
        {
            printf("Deleting ... %s %s %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
             for (int j = i; j < addressBook->contactCount - 1; j++)
              {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
              }

            addressBook->contactCount--;
            printf("contact deleted");
            return;
        }
    }
            printf("Contact not found!");
}
int valid_name(char *name,AddressBook *addressBook)
{
    // check invalid and duplicate values
    int i =0;
    while(name[i] != '\0')
    {
        char ch = name[i];
        if(!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch == ' ')))
        {
            return 0;
        }
        i++;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            return 0;
        }
    
    }
    return 1;
}

int valid_phone(char *phone,AddressBook *addressBook)
{
    // check invalid and duplicate values
    int i =0;
    int len = strlen(phone);
    if(len != 10)
    {
        return 0;
    }
    while(phone[i] != '\0')
    {
        
        char ch = phone[i];
        if(!(ch >= '0' && ch <= '9'))
        {
            return 0;
        }
        i++;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            return 0;
        }
    
    }
    return 1;
}
#include <string.h>

int valid_email(char *email, AddressBook *addressBook) 
{
    if (strchr(email, '@') == NULL || strchr(email, '.') == NULL)
     {
        return 0;
     }

    if (strstr(email, "@gmail.com") == NULL)
     {
        return 0;
     }

    
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email, email) == 0) {
            return 0; 
        }
    }

    return 1;
}


#include <stdio.h>
#include<string.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *file = fopen("Contacts.csv", "w");
    if (!file) {
        printf("Error opening file.\n");
        return;
    }

    fprintf(file, "%d\n", addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(file, "%-30s %-30s %-30s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(file);
}


void loadContactsFromFile(AddressBook *addressBook) 
{
     FILE *fptr = fopen("contacts.csv", "r");
    if (fptr == NULL)
    {
        printf("File not found\n");
        return;
    }
    fscanf(fptr, "%d\n", &addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fptr);
}
#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");

    if(fp == NULL)
    {
        printf("Error opening the file.\n");
        return;
    }

    fprintf(fp, "Name,Phone,Email\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "r");

    if(fp == NULL)
    {
        printf("No saved contacts found.\n");
        return;
    }

    addressBook->contactCount = 0;

    char line[150];

    /* Skip header */
    fgets(line, sizeof(line), fp);

    while(addressBook->contactCount < MAX_CONTACTS &&
          fgets(line, sizeof(line), fp) != NULL)
    {
        sscanf(line, "%49[^,],%19[^,],%49[^\n]",
               addressBook->contacts[addressBook->contactCount].name,
               addressBook->contacts[addressBook->contactCount].phone,
               addressBook->contacts[addressBook->contactCount].email);

        addressBook->contactCount++;
    }

    fclose(fp);

    printf("Contacts loaded successfully.\n");
}
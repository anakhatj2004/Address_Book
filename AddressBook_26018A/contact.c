#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

#include <ctype.h>

int validate_name(char name[]);
int validate_phone(char phone[]);
int validate_email(char email[]);
int duplicateEmail(AddressBook *addressBook);
int duplicatePhone(AddressBook *addressBook);


void listContacts(AddressBook *addressBook, int sortCriteria)
{
    int i;
    int j;
    Contact temp;

    for(i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(j = i + 1; j < addressBook->contactCount; j++)
        {
            if(sortCriteria == 1 && strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
       {
       temp = addressBook->contacts[i];
       addressBook->contacts[i] = addressBook->contacts[j];
       addressBook->contacts[j] = temp;
     }
     else if(sortCriteria == 2 && strcmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone) > 0)
      {
       temp = addressBook->contacts[i];
       addressBook->contacts[i] = addressBook->contacts[j];
         addressBook->contacts[j] = temp;
            }
            else if(sortCriteria == 3 && strcmp(addressBook->contacts[i].email, addressBook->contacts[j].email) > 0)
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    printf("\n--------------------------------------------------\n");
    printf("Name\t\tPhone\t\tEmail\n");
    printf("--------------------------------------------------\n");

    for(i = 0; i < addressBook->contactCount; i++)
    {
        printf("%s\t%s\t%s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("--------------------------------------------------\n");
}

    // Sort contacts based on the chosen criteria

    void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);


void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
{
    printf("Address book is full.\n");
    return;
}
    do 
    {
    printf("Enter the name:");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);
    }
    while (validate_name(addressBook->contacts[addressBook->contactCount].name)==0);
    
    do
    {
    printf("Enter E-mail Id :");
    scanf("%s", addressBook->contacts[addressBook->contactCount].email);
    }
   while(validate_email(addressBook->contacts[addressBook->contactCount].email)==0 ||  duplicateEmail(addressBook)==1);
 

   do 
   {
    printf("Enter mobile number:");
scanf("%s", addressBook->contacts[addressBook->contactCount].phone);
   }
while(validate_phone( addressBook->contacts[addressBook->contactCount].phone)==0 || duplicatePhone(addressBook) == 1);

      addressBook->contactCount++;
      printf("Contact added successfully.\n");
      
      
	/* Define the logic to create a Contacts */
    
}

void searchContact(AddressBook *addressBook) 
{
    int choice;
    int found=0;
    printf("\n Search by\n");
    printf("1.Name:\n");
    printf("2.Phone number:\n");
    printf("3.E-mail:\n");
    printf("Enter the choice:");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        char searchName[50];
        printf("Enter name: ");
        scanf(" %[^\n]", searchName);
        for(int i = 0; i < addressBook->contactCount; i++)
        {

          if(strncasecmp(addressBook->contacts[i].name,
               searchName,
               strlen(searchName)) == 0)
           {
             printf("\nContact Found\n");
printf("-------------------------\n");
printf("Name  : %s\n", addressBook->contacts[i].name);
printf("Phone : %s\n", addressBook->contacts[i].phone);
printf("Email : %s\n", addressBook->contacts[i].email);
printf("-------------------------\n");
            found=1;

           }
        }  
        if(found== 0)
        {
            printf("not found\n");
        }
        break;

        case 2 :

        char searchPhone[30];
        printf("Enter phone number: ");
          scanf(" %[^\n]", searchPhone);
          for(int i = 0; i < addressBook->contactCount; i++)
          {
             if(strcmp(searchPhone, addressBook->contacts[i].phone)==0)
           {
            printf("\nContact Found\n");
printf("-------------------------\n");
printf("Name  : %s\n", addressBook->contacts[i].name);
printf("Phone : %s\n", addressBook->contacts[i].phone);
printf("Email : %s\n", addressBook->contacts[i].email);
printf("-------------------------\n");
             
            found=1; 
          }
        }

    if(found == 0)
    {
        printf("not found\n");
    }

    break;
     case 3 :
        char searchEmail[30];
        printf("Enter Email: ");
          scanf(" %[^\n]", searchEmail);
          for(int i = 0; i < addressBook->contactCount; i++)
          {
             if(strcasecmp(searchEmail, addressBook->contacts[i].email)==0)
           {
            printf("\nContact Found\n");
printf("-------------------------\n");
printf("Name  : %s\n", addressBook->contacts[i].name);
printf("Phone : %s\n", addressBook->contacts[i].phone);
printf("Email : %s\n", addressBook->contacts[i].email);
printf("-------------------------\n");
            found=1; 
          }
        }

    if(found == 0)
    {
        printf("not found\n");
    }

    break;
        
    }

    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{
     char searchName[50];
    int choice;
    int found = 0;
    int i;

    printf("Enter the name of the contact to edit: ");
    scanf(" %[^\n]", searchName);

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(searchName, addressBook->contacts[i].name) == 0)
        {
            found = 1;

            printf("\nWhat do you want to edit?\n");
            printf("1. Name\n");
            printf("2. Phone\n");
            printf("3. Email\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                {
                char newName[50];

                 do
             {
              printf("Enter new name: ");
              scanf(" %[^\n]", newName);
             }
             while(validate_name(newName) == 0);

               strcpy(addressBook->contacts[i].name, newName);
              printf("Name updated successfully.\n");
             break;
                }

 case 2:
 {
     char newPhone[20];
    
    int duplicate;
      int j;
    do
      {
      duplicate = 0;
    printf("Enter new phone number: ");
    scanf("%s", newPhone);

      if(validate_phone(newPhone) == 1)
       {
        for(j = 0; j < addressBook->contactCount; j++)
        {
    if(j != i && strcmp(newPhone, addressBook->contacts[j].phone) == 0)
     {
        duplicate = 1;
         break;
         }
        }              
       }
      }
    while(validate_phone(newPhone) == 0 || duplicate == 1);

  strcpy(addressBook->contacts[i].phone, newPhone);
      printf("Phone number updated successfully.\n");
                   
      break;
              
    }

      case 3:
      {
          char newEmail[50];
         int duplicate;
          int j;

           do
          {
       duplicate = 0;

      printf("Enter new email: ");
     scanf("%s", newEmail);
     if(validate_email(newEmail) == 1)
        {
          for(j = 0; j < addressBook->contactCount; j++)
         {
        if(j != i && strcmp(newEmail, addressBook->contacts[j].email) == 0)
       {
        duplicate = 1;
           break;
            }
           }
            }
             }
          while(validate_email(newEmail) == 0 || duplicate == 1);

          strcpy(addressBook->contacts[i].email, newEmail);
             printf("Email updated successfully.\n");
            break;
                }

                default:
                    printf("Invalid choice.\n");
            }

            break;
        }
    }

    if(found == 0)
    {
        printf("Contact not found.\n");
    }
}

	void deleteContact(AddressBook *addressBook)
{
    char searchName[50];
    int found = 0;
    int i;
    int j;

    printf("Enter the name of the contact to delete: ");
    scanf(" %[^\n]", searchName);

   for(i = 0; i < addressBook->contactCount; i++)
{
    if(strcasecmp(searchName, addressBook->contacts[i].name) == 0)
    {
        found = 1;

        for(j = i; j < addressBook->contactCount - 1; j++)
        {
            addressBook->contacts[j] = addressBook->contacts[j + 1];
        }

        addressBook->contactCount--;

        printf("Contact deleted successfully.\n");
        break;
    }
}
    if(found == 0)
    {
        printf("Contact not found.\n");
    }
}
   
int validate_name(char name[])
{
    int i;

    if(name[0] == '\0')
    {
        return 0;
    }

    for(i = 0; name[i] != '\0'; i++)
    {
        if(!isalpha(name[i]) && name[i] != ' ')
        {
            return 0;
        }
    }

    return 1;
}
 int validate_phone( char phone [])
 {
    
    if(strlen(phone)!=10)
    return 0;
else
for(int i=0;i<10;i++)
{
   if(!isdigit(phone[i]))
   {
        return 0;
   }
}  
    return 1;
}
 
 
    int validate_email(char email[])
{
    int i;
    int atCount = 0;
    int atPosition = -1;
    int dotAfterAt = 0;

    if(email[0] == '\0')
        return 0;

    for(i = 0; email[i] != '\0'; i++)
    {
        if(email[i] == '@')
        {
            atCount++;
            atPosition = i;
        }
    }

    if(atCount != 1)
        return 0;

    if(atPosition == 0 || email[atPosition + 1] == '\0')
        return 0;

    for(i = atPosition + 1; email[i] != '\0'; i++)
    {
        if(email[i] == '.')
            dotAfterAt = 1;
    }

    if(dotAfterAt == 0)
        return 0;

    return 1;

}
int duplicateEmail(AddressBook *addressBook)
{
    int i;

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email,
                  addressBook->contacts[addressBook->contactCount].email) == 0)
        {
            return 1;
        }
    }

    return 0;
}
int duplicatePhone(AddressBook *addressBook)
{
    int i;

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,
                  addressBook->contacts[addressBook->contactCount].phone) == 0)
        {
            return 1;
        }
    }

    return 0;
}
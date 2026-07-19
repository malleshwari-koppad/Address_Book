#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"


void saveContactsToFile(AddressBook *addressBook)
{
    // Open file in write mode (overwrites existing data)
    FILE *fp = fopen("contacts.txt", "w");

    if(fp == NULL)
    {
        perror("File");   // print error if file not opened
        return;
    }

    // Save total number of contacts in file
    fprintf(fp, "#%d\n", addressBook->contactCount);

    // Write each contact in CSV format: name,phone,email
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);  // close file after writing
}


void loadContactsFromFile(AddressBook *addressBook)
{
    // Open file in read mode
    FILE *fp = fopen("contacts.txt", "r");

    if(fp == NULL)
    {
        addressBook->contactCount = 0; // no file means no contacts
        return;
    }

    addressBook->contactCount = 0;
    int count;

    // Read header line (#count)
    if(fscanf(fp, "#%d\n", &count) != 1)
    {
        addressBook->contactCount = 0;
        fclose(fp);
        return;
    }

    // Read contacts until file ends or max limit reached
    while(addressBook->contactCount < MAX_CONTACTS)
    {
        int ret = fscanf(fp, " %49[^,],%19[^,],%49[^\n]\n",
            addressBook->contacts[addressBook->contactCount].name,
            addressBook->contacts[addressBook->contactCount].phone,
            addressBook->contacts[addressBook->contactCount].email);

        // stop if reading fails
        if(ret != 3)
            break;

        addressBook->contactCount++;  // increase count after successful read
    }

    fclose(fp); // close file after reading
}

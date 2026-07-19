#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"
#include <ctype.h>
#include<unistd.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

int foundFlag = 0;
int foundIndex[MAX_CONTACTS];
int foundCount = 0;
/*--------------LIST CONTACT-----------------------*/
void listContacts(AddressBook *addressBook) 
{
    printf("\n");
    {
        //loading animation
        for(int i=0;i<100;i++)
        {
            printf("Loading............%d%% \r",i);//For loading contects
            usleep(30000);//stops execution for 0.03 seconds
            fflush(stdout);// to clear output buffer and to display output immediately
        }
        printf("\033[2K\r");// clear loading line
    }
    //If no contacts exist
    if(addressBook->contactCount == 0)
    {
        printf(RED "No contacts available\n" RESET);
        return;
    }

    printf(BLUE "\nTotal contacts: %d\n" RESET, addressBook->contactCount);
    //print table header
    printf(CYAN "\n%-5s %-20s %-25s %-30s\n" RESET, "No", "Name", "Phone number", "Email");
    printf("--------------------------------------------------------------------------------\n");
    //print all contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-25s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}



/*------------------Initialize-----------------------*/
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    
    loadContactsFromFile(addressBook);
}
/*----------------Save and exist-------------------*/
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Validate email format according to rules
int validateEmail(char *email)
{
    int atCount = 0, dotCount = 0;

    for(int i = 0; email[i]; i++)
    {
        // ppercase not allowed
        if(isupper(email[i]))
            return -9;

        if(email[i] == '@') atCount++;
        else if(email[i] == '.') dotCount++;
        else if(!isalnum(email[i]) && email[i] != '@' && email[i] != '.')
            return 0;
    }

    if(atCount != 1) return -1;
    if(dotCount < 1) return -2;

    char *at = strchr(email, '@');
    char *dot = strrchr(email, '.');

    if(dot < at) return -3;
    if(dot == at + 1) return -4;
    if(*(dot + 1) == '\0') return -5;

    if(at == email) return -6;

    // domain (gmail) part validation
    for(char *p = at + 1; p < dot; p++)
    {
        if(!isalpha(*p))
            return -6;
    }

    // extension validation
    for(char *p = dot + 1; *p != '\0'; p++)
    {
        if(!isalpha(*p))
            return -7;
    }

    //  STRICT GMAIL ONLY
    if(strcmp(at + 1, "gmail.com") != 0)
        return -8;

    return 1;
}


  


/*-------------Create Contact -------------------*/
void createContact(AddressBook *addressBook)
{
    int i = addressBook->contactCount;

    if(i >= MAX_CONTACTS)
        return;

    int valid;
    int cha = 3;
    
    //------------NAME -----------------//
    do
{
    valid = 1;

    printf(BLUE "Enter the name: " RESET);
    scanf(" %49[^\n]", addressBook->contacts[i].name);

    int len = strlen(addressBook->contacts[i].name);

    if(len < 4)
    {
        printf(YELLOW "Name must contain at least 4 characters\n" RESET);
        valid = 0;
    }

    for(int j = 0; addressBook->contacts[i].name[j] != '\0'; j++)
    {
        if(!isalpha(addressBook->contacts[i].name[j]) &&
           addressBook->contacts[i].name[j] != ' ')
        {
            printf(YELLOW "Name should contain only alphabets and spaces\n" RESET);
            valid = 0;
            break;
        }
    }

    if(!valid)
    {
        cha--;
        if(cha == 0)
        {
            printf(RED "No chances left!\n" RESET);
            return;
        }
        printf(YELLOW "Try again (%d chances left)\n\n" RESET, cha);
    }

} while(!valid);

    
    // -------- PHONE --------------
    cha = 3;

    do
    {
        valid = 1;

        printf(BLUE "Enter phone number: " RESET);
        scanf("%19s", addressBook->contacts[i].phone);

        if(strlen(addressBook->contacts[i].phone) != 10)
        {
            printf(YELLOW "Give 10 digits number\n" RESET);
            valid = 0;
        }
        else
        {
            if(addressBook->contacts[i].phone[0] < '6' ||
               addressBook->contacts[i].phone[0] > '9')
            {
                printf(YELLOW "1st digit should be 6 to 9\n" RESET);
                valid = 0;
            }

            for(int j = 0; addressBook->contacts[i].phone[j] != '\0'; j++)
            {
                if(!isdigit(addressBook->contacts[i].phone[j]))
                {
                    printf(YELLOW "Only digits allowed\n" RESET);
                    valid = 0;
                    break;
                }
            }

            for(int k = 0; k < addressBook->contactCount; k++)
            {
                if(strcmp(addressBook->contacts[k].phone,
                          addressBook->contacts[i].phone) == 0)
                {
                    printf(YELLOW "Number already exists\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }

        if(!valid)
        {
            cha--;

            if(cha == 0)
            {
                printf(RED "No chances left!\n" RESET);
                return;
            }
            printf(YELLOW "Try again (%d chances left)\n\n" RESET, cha);
        }

    } while(!valid);
    // -------- EMAIL -------------
char email[50];
cha=3;

do
{
    valid = 1;

    printf(BLUE "Enter email: " RESET);
    scanf("%49s", email);

    int res = validateEmail(email);

    if(res == 0)
        printf(YELLOW "Invalid symbol in email\n" RESET);
    else if(res == -1)
        printf(YELLOW "Email must contain exactly one @\n" RESET);
    else if(res == -2)
        printf(YELLOW "Email must contain at least one dot\n" RESET);
    else if(res == -3)
        printf(YELLOW "Dot must appear after @\n" RESET);
    else if(res == -4)
        printf(YELLOW "Invalid domain format\n" RESET);
    else if(res == -5)
        printf(YELLOW "No characters after domain\n" RESET);
    else if(res == -6)
        printf(YELLOW "Only alphabets allowed after @\n" RESET);
    else if(res == -7)
        printf(YELLOW "Only alphabets allowed after .\n" RESET);
    else if(res == -9)
        printf(YELLOW "Uppercase letters not allowed in email\n" RESET);
    else if(res == -8)
        printf(YELLOW "Email must be only @gmail.com\n" RESET);


    if(res != 1)
        valid = 0;

    // uniqueness check
    for(int k = 0; k < addressBook->contactCount; k++)
    {
        if(strcmp(addressBook->contacts[k].email, email) == 0)
        {
            printf(YELLOW "Email must be unique\n" RESET);
            valid = 0;
            break;
        }
    }

    if(!valid)
    {
        cha--;
        if(cha == 0)
        {
            printf(RED "No chances left\n" RESET);
            return;
        }
        printf(YELLOW "Try again (%d chances left)\n", cha);
    }

} while(!valid);

strcpy(addressBook->contacts[i].email, email);
    addressBook->contactCount++;
}

void to_lower_str(char *src, char *dest)
{
    int i;
    for(i = 0; src[i]; i++)
    {
        dest[i] = tolower(src[i]);
    }
    dest[i] = '\0';
}

void searchContact(AddressBook *addressBook) 
{
    int choice;
    foundFlag = 0;
    foundCount = 0;   //RESET ADDED

    printf(CYAN "\nSearch by:\n" RESET);
    printf(CYAN "1. Name\n" RESET);
    printf(CYAN "2. Phone number\n" RESET);
    printf(CYAN "3. Email\n" RESET);
    printf(CYAN "4. Exit\n" RESET);
    printf(BLUE "Enter your choice: " RESET);

    if(scanf("%d", &choice) != 1)
    {
        printf(RED "Invalid input! Please enter numbers only\n" RESET);
        while(getchar() != '\n');
        return;
    }
    if(choice == 4)
    {
        printf(GREEN "Exiting search...\n" RESET);
        return;
    }

    if(choice < 1 || choice > 3)
    {
        printf(RED "Invalid choice\n" RESET);
        return;
    }

    // ---------------- NAME ----------------
    if(choice == 1)
    {
        char key[50];
        int valid;
        int found = 0;
        int cha = 3;
        int headerPrinted = 0;

        do
        {
            found = 0;
            foundFlag = 0;

            printf(BLUE "\nEnter name to search: " RESET);
            scanf(" %49[^\n]", key);

            valid = 1;
            for(int i = 0; key[i] != '\0'; i++)
            {
                if(!isalpha(key[i]))
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                printf(YELLOW "Invalid input! Only alphabets allowed\n" RESET);
                return;
            }

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                char name_l[50], key_l[50];

                to_lower_str(addressBook->contacts[i].name, name_l);
                to_lower_str(key, key_l);

                if(strstr(name_l, key_l))
                {
                    // 
                    foundIndex[foundCount] = i;
                    foundCount++;

                    found++;
                    foundFlag = 1;

                    if(headerPrinted == 0)
                    {
                        printf(CYAN "\n%-5s %-20s %-25s %-30s\n" RESET,
                               "No", "Name", "Phone number", "Email");
                        printf("--------------------------------------------------------------------------------\n");
                        headerPrinted = 1;
                    }

                    printf("%-5d %-20s %-25s %-30s\n",
                           found,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                }
            }

            if(found == 0)
            {
                cha--;

                if(cha == 0)
                {
                    printf(RED "Contact not found\n" RESET);
                    return;
                }

                printf(YELLOW "Contact not found! Try again (%d chances left)\n" RESET, cha);
            }

        } while(found == 0);
    }

    // ---------------- PHONE ----------------
    else if(choice == 2)
    {
        char phone[20];
        int found = 0, cha = 3;

        do
        {
            printf(BLUE "\nEnter phone number: " RESET);
            scanf("%19s", phone);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    // 
                    foundIndex[foundCount] = i;
                    foundCount++;

                    printf("\n%-20s %-25s %-30s\n", "Name", "Phone number", "Email");
                    printf("--------------------------------------------------------------------------\n");

                    printf("%-20s %-25s %-30s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found = 1;
                    foundFlag = 1;
                    break;
                }
            }

            if(found)
                break;

            cha--;

            if(cha == 0)
            {
                printf(RED "Contact not found\n" RESET);
                return;
            }

            printf(YELLOW "Not found! Try again (%d chances left)\n" RESET, cha);

        } while(1);
    }

    // ---------------- EMAIL --------------------
    else if(choice == 3)
    {
        char email[50];
        int found = 0;
        int cha = 3;
        int headerPrinted = 0;

        do
        {
            printf(BLUE "\nEnter email: " RESET);
            scanf("%s", email);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    // 
                    foundIndex[foundCount] = i;
                    foundCount++;

                    if(headerPrinted == 0)
                    {
                        printf("\n%-20s %-25s %-30s\n", "Name", "Phone number", "Email");
                        printf("--------------------------------------------------------------------------\n");
                        headerPrinted = 1;
                    }

                    printf("%-20s %-25s %-30s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found = 1;
                    foundFlag = 1;
                    break;
                }
            }

            if(found)
                break;

            cha--;

            if(cha == 0)
            {
                printf(RED "Contact not found\n" RESET);
                return;
            }

            printf(YELLOW "Not found! Try again (%d chances left)\n" RESET, cha);

        } while(!found);
    }
}





/*--------------edit contact---------------------*/
void editContact(AddressBook *addressBook)
{
    foundCount = 0;
    foundFlag = 0;

    if(addressBook->contactCount == 0)
    {
        printf(RED "No contacts to edit\n" RESET);
        return;
    }

    searchContact(addressBook);

    if(foundFlag == 0)
    {
        printf(RED "No contacts to edit\n" RESET);
        return;
    }


    

    int select;

    printf(BLUE "\n Which contact number to edit? " RESET);
    scanf("%d", &select);

    if(select < 1 || select > foundCount)
    {
        printf(RED "Invalid selection\n" RESET);
        return;
    }

    int index = foundIndex[select - 1];

    int choice;
    printf(BLUE "\nWhat do you want to edit?\n" RESET);
    printf(BLUE "1. Name\n" RESET);
    printf(BLUE "2. Phone\n" RESET);
    printf(BLUE "3. Email\n" RESET);
    printf(BLUE "4. Exit\n" RESET);
    printf(BLUE "Enter choice: " RESET);

    scanf("%d", &choice);
    if(choice == 4)
    {
        printf(GREEN "Exiting search...\n" RESET);
        return;
    }

    int cha = 3;
    int valid;

    // ---------------- NAME ----------------
    if(choice == 1)
    {
        char newName[50];

        do
        {
            valid = 1;

            printf(BLUE "Enter new name: " RESET);
            scanf(" %49[^\n]", newName);
            if(strlen(newName) < 4)
            {
                printf(YELLOW "Name must contain at least 4 characters\n" RESET);
                valid = 0;
            }

            for(int j = 0; newName[j] != '\0'; j++)
            {
                if(!isalpha(newName[j]) && newName[j] != ' ')
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                cha--;
                printf(YELLOW "Invalid name! Only alphabets and spaces are allowed\n" RESET);
                if(cha == 0)
                {
                    printf(RED "No chances left\n" RESET);
                    return;
                }

                printf(YELLOW "Try again (%d chances left)\n" RESET, cha);
            }

        } while(!valid);

        strcpy(addressBook->contacts[index].name, newName);
        printf(GREEN "Name updated successfully\n" RESET);
    }

    // ---------------- PHONE ----------------
    else if(choice == 2)
    {
        char newPhone[20];

        do
        {
            valid = 1;

            printf(BLUE "Enter new phone: " RESET);
            scanf("%19s", newPhone);

            if(strlen(newPhone) != 10)
            {
                printf(YELLOW "Phone must be 10 digits\n" RESET);
                valid = 0;
            }
            else if(newPhone[0] < '6' || newPhone[0] > '9')
            {
                printf(YELLOW "First digit must be 6-9\n" RESET);
                valid = 0;
            }
            else
            {
                for(int j = 0; newPhone[j] != '\0'; j++)
                {
                    if(!isdigit(newPhone[j]))
                    {
                        printf(YELLOW "Only digits allowed\n" RESET);
                        valid = 0;
                        break;
                    }
                }

                for(int k = 0; k < addressBook->contactCount; k++)
                {
                    if(k != index &&
                       strcmp(addressBook->contacts[k].phone, newPhone) == 0)
                    {
                        printf(RED "Number already exists\n" RESET);
                        valid = 0;
                        break;
                    }
                }
            }

            if(!valid)
            {
                cha--;

                if(cha == 0)
                {
                    printf(RED "No chances left\n" RESET);
                    return;
                }

                printf(YELLOW "Try again (%d chances left)\n" RESET, cha);
            }

        } while(!valid);

        strcpy(addressBook->contacts[index].phone, newPhone);
        printf(GREEN "Phone updated successfully\n" RESET);
 
    }

    // ---------------- EMAIL ----------------
   else if(choice == 3)
    {
        char newEmail[50];

        do
        {
            valid = 1;

            printf(BLUE "Enter new email: " RESET);
            scanf("%49s", newEmail);

            int res = validateEmail(newEmail);

            if(res == 0)
                printf(YELLOW "Invalid symbol in email\n" RESET);
            else if(res == -1)
                printf(YELLOW "Email must contain exactly one @\n" RESET);
            else if(res == -2)
                printf(YELLOW "Email must contain at least one dot\n" RESET);
            else if(res == -3)
                printf(YELLOW "Dot must appear after @\n" RESET);
            else if(res == -4)
                printf(YELLOW "Invalid format\n" RESET);
            else if(res == -5)
                printf(YELLOW "No characters after domain\n" RESET);
            else if(res == -6)
                printf(YELLOW "Only alphabets allowed in domain\n" RESET);
            else if(res == -7)
                printf(YELLOW "Only alphabets allowed after .\n" RESET);
            else if(res == -8)
                printf(YELLOW "Email must be only @gmail.com\n" RESET);
            else if(res == -9)
                printf(YELLOW "Uppercase letters not allowed\n" RESET);

            if(res != 1)
                valid = 0;

            // uniqueness check
            for(int k = 0; k < addressBook->contactCount; k++)
            {
                if(k != index &&
                strcmp(addressBook->contacts[k].email, newEmail) == 0)
                {
                    printf(YELLOW "Email must be unique\n" RESET);
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                cha--;

                if(cha == 0)
                {
                    printf(RED "No chances left\n" RESET);
                    return;
                }

                printf(YELLOW "Try again (%d chances left)\n" RESET, cha);
            }

        } while(!valid);

        strcpy(addressBook->contacts[index].email, newEmail);
        printf(GREEN "Email updated successfully\n" RESET);
    }
}



    


// Function to delete a contact with search, selection, exit and confirmation
void deleteContact(AddressBook *addressBook)
{
    foundCount = 0;
    foundFlag = 0;

    // No contacts case
    if(addressBook->contactCount == 0)
    {
        printf(RED "No contacts to delete\n" RESET);
        return;
    }

    // Search contact
    searchContact(addressBook);

    // If user exited search or no results
    if(foundFlag == 0)
    {
        printf(YELLOW "Delete cancelled or no contacts found\n" RESET);
        return;
    }

    int select;

    //  Select contact (with exit option)
    printf(BLUE "\nEnter contact number to delete (0 to exit): " RESET);

    if(scanf("%d", &select) != 1)
    {
        printf(RED "Invalid input! Enter numbers only\n" RESET);
        while(getchar() != '\n'); // clear buffer
        return;
    }

    // Exit option
    if(select == 0)
    {
        printf(YELLOW "Delete cancelled\n" RESET);
        return;
    }

    // Invalid selection
    if(select < 1 || select > foundCount)
    {
        printf(RED "Invalid selection\n" RESET);
        return;
    }

    int delIndex = foundIndex[select - 1];

    //Confirmation
    char confirm;
    printf(BLUE "Are you sure you want to delete? (y/n): " RESET);
    scanf(" %c", &confirm);

    if(confirm != 'y' && confirm != 'Y')
    {
        printf(YELLOW "Delete cancelled\n" RESET);
        return;
    }

    //Shift contacts
    for(int i = delIndex; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    //Save to file
    saveContactsToFile(addressBook);

    printf(GREEN "Contact deleted successfully\n" RESET);
}
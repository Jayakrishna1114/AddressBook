/*
NMAE       : JAYAKRISHNA
DATE       :  10-DEC-2025
PROJECT    : Address Book Management System
DESCRIPTION: Main file to run the Address Book Management System

*/

#include <stdio.h>
#include "contact.h"
#include "ui.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
   

    do {
        printf(ORANGE"\nAddress Book Menu:\n"RESET);
        printf(GREEN"*******************\n"RESET);
        printf(BLUE"1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n"RESET);
        printf(PINK"Enter your choice: "RESET);
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf
        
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
            case 5:          
                listContacts(&addressBook);//,sortChoice);
                break;
            case 6:
                printf(BLUE"Saving Contacts...🤗\n"RESET);
                saveContactsToFile(&addressBook);
                break;
            case 7:
                printf(GREEN"Exiting Contacts...🙌🤗\n"RESET);

                printf(YELLOW"Address Book closed successfully... Byeee👋\n"RESET);
                break;
            default:
                printf(RED"Invalid choice. Please try again...🤝\n"RESET);
        }
    } while (choice != 7);
    
       return 0;
}

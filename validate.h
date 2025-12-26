#ifndef VALIDATE_H
#define VALIDATE_H
#include "contact.h"

//AddressBook *addressBook;// Global AddressBook pointer for duplicate checks

int validateName(char name[]); // Function Declaration to validate name

int validatePhone(char phone[]);// Function declaration  to validate phone number

int validateEmail(char email[]);// Function declaration to validate email

int checkDuplicatename(char name[],AddressBook *addressBook);
int checkDuplicateno(char phone[],AddressBook *addressBook);
int checkDuplicatmail(char email[],AddressBook *addressBook);    
#endif
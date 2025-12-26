#include <stdio.h>
#include "file.h"
#include "ui.h"

void saveContactsToFile(AddressBook *addressBook) {

    FILE *fptr; //file pointer
   
    fptr = fopen("contacts.csv","w"); // Open file in write mode
    if(fptr == NULL) //error checking
     {
        printf(RED"Error opening file for writing.\n"RESET);
        return;
    }
    fprintf(fptr,"#%d\n",addressBook->contactCount); // Write contact count as first line
    for(int i = 0; i < addressBook->contactCount; i++) 
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,
                                   addressBook->contacts[i].phone,
                                   addressBook->contacts[i].email); // Write each contact in CSV format
    }
    fclose(fptr); // Close the file

  
}

void loadContactsFromFile(AddressBook *addressBook) 
{
     FILE *fptr; //file pointer
    fptr = fopen("contacts.csv","r"); // Open file in read mode

    if(fptr == NULL)  //error checking
    {
        printf(RED"Error opening file for writing.\n"RESET);
        return;
    }
    fscanf(fptr,"#%d\n",&addressBook->contactCount); // Write contact count as first line
    for(int i = 0; i < addressBook->contactCount; i++) 
    {
        //reading each contact in CSV format
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,
                                   addressBook->contacts[i].phone,
                                   addressBook->contacts[i].email); // Write each contact in CSV format
    }
    fclose(fptr); // Close the file
    
}

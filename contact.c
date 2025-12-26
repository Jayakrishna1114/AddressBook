#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validate.h"
#include "ui.h"


void listContacts(AddressBook *addressBook) //function to list all contacts
{
    if (addressBook->contactCount == 0) //condition to check no contacts
    {
        printf(RED "No contacts found.\n" RESET);//print message in red color
        return;
    }
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++) // Bubble sort to sort contacts by name
        {
            for (int j = 0; j < addressBook->contactCount - 1 - i; j++) //checking inner loop
            {
                if (strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0) //case insensitive comparison
                {
                    Contact temp = addressBook->contacts[j]; //swap contacts
                    addressBook->contacts[j] = addressBook->contacts[j + 1];//swap contacts
                    addressBook->contacts[j + 1] = temp; //swap contacts
                }
            }
        }
    }

    printf("\n");
    int c = 32; //ascii value space

    printf("%35c"PINK"LIST OF CONTACTS..🤗\n"RESET,c); // to display title
    
    printf("%35c"ORANGE"********************\n"RESET,c);
    const char *strline =("|-----------------------------------------------------------------------------------------------|\n"); // storing lines as string
    printf("%s",strline); //print line

    printf("|%-15s| %-35s| %-28s| %-40s""%9s", YELLOW"S.No"RESET,  BLUE"Name"RESET,   PINK"Phone"RESET,   GREEN"Email"RESET,"|\n");
    
       printf("%s",strline);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf(PINK"|%-5d |"RESET  GREEN" %-25s |"RESET   BLUE"%-20s|"RESET  "%-35s    |\n",
               i + 1,
              addressBook->contacts[i].name,
              addressBook->contacts[i].phone,
              addressBook->contacts[i].email);
        

                 printf("%s",strline);
    }
    printf("|Total Contacts :%20d" "%60s\n", addressBook->contactCount , "|"); // to display total cotacts in number
       printf("%s",strline);
}

    

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook);
    
     //Load contacts from file during initialization (After files) 
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
    int res;
    do
    {
                                        // To read name
                                        /******************** */
        printf(RED"CREATE CONTACT..🤗\n"RESET);
        printf(BLUE"******************\n"RESET);

     
        printf("Enter name (Only Characters): "); //prompt user for name
        scanf("%[^\n]", name); //read name from user
        getchar(); // to consume the newline character left by scanf
       res =   validateName(name); // validate name

      if(res == 0)
      {
        printf(RED"Invalid name! Please try again...🤝\n"RESET);
      }
      else
        {
            // If name is valid, break the loop
            break;
        }

    } while (res == 0);//repeat until name is valid

    // printf("Valid name entered: %s\n", name);
     //printf(GREEN"Name validation successful...👍\n"RESET);
     printf("\n");
    

        // To read phone number
        /************************/
            char phone[20];
            int result,flag;
             
        do
        {
            
            printf("Enter phone number 📲(Only Digits): "); //prompt user for phone number
            scanf("%s", phone); //read phone number from user
             result = validatePhone(phone); //validate phone number
            if(result == 0)
            {
                printf(RED"Invalid phone number! Phone number must be 10 digits...🤝\n"RESET);
            }
            else
            {
                flag = 0; // reset flag before checking duplicates
                for(int i = 0; i < addressBook->contactCount; i++) // Check for duplicate phone number
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0) // Compare phone numbers
                    {
                        flag  = 1; // Duplicate found
                        
                        break; //stop searching
                    }
                }
                if(flag)
                {
                    printf(RED"Phone number already exists! Please try again...🤝\n"RESET);
                    result= 0; // set result to 0 to continue the loop
                }
                
            }
        } while (result == 0);//repeat until phone number is valid

            //printf("Valid phone number entered: %s\n", phone);
            //printf(GREEN"Phone number validation successful...👍\n"RESET);
            printf("\n");
           
   

        // To read email
        /***********************/
        char email[50];
        int ret,flag1;
        
        do
        {
            
            printf("Enter email📩(Ex :- abc148@gmail.com): "); //prompt user for email
            scanf("%s", email); //read email from user
             ret = validateEmail(email); //validate email
            if(ret == 0)
            {
                printf(RED"Invalid email! Please try again...🤝\n"RESET);
            }
            else
            {
                flag1 = 0; // reset flag1 before checking duplicates
                 for(int i = 0; i < addressBook->contactCount; i++) // Check for duplicate email
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0)  // Compare emails
                    {
                        flag1  = 1; // Duplicate found
                        
                        break; //stop searching
                    }
                }
                if(flag1)
                {
                    printf(RED"  Email already exists! Please try again...🤝\n"RESET);
                    ret = 0; // set result to 0 to continue the loop
                }
                
               
            }
        } while (ret == 0);//repeat until email is valid
        
            //printf("Valid email entered: %s\n", email);
            //printf(GREEN"Email Validation Successful...👍\n"RESET);
            printf("\n");
            printf(YELLOW"Contact created successfully...🤗\n"RESET);


    
    strcpy(addressBook->contacts[addressBook->contactCount].name, name); // Store name to structure

    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone); // Store phone number to structure

    strcpy(addressBook->contacts[addressBook->contactCount].email, email); // Store email to structure

    addressBook->contactCount++; // Increment contact count
    printf("Total Contacts count = %d\n",addressBook->contactCount);
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

   // listContacts(addressBook); // This prints all saved contacts so the user can choose which contact to search.
       
    int choice;
    do
    {   
        printf(ORANGE"\nSEARCH MENU:\n"RESET);
        printf(GREEN"************\n"RESET);
        printf(BLUE"1.Search by Name\n");
        printf("2.Search by Phone Number\n");
        printf("3.Search by Mail ID\n");
        printf("4.Exit\n"RESET);      
        printf(PINK"Enter your choice: "RESET);        
        scanf("%d",&choice);
        getchar();
        switch(choice)
        {
            /*case 1:
                searchbyname(addressBook);
                break;
            case 2:
                searchbyphone(addressBook);
                break;
            case 3:
                searchbymail(addressBook);
                break;*/
            case 1: case 2: case 3: search(addressBook,choice); //function call to search contact
                     break;
            case 4:
                printf(YELLOW"Exiting Search Menu..👋\n"RESET); 
                break;
            default:
                printf(RED"Error..😤\n"RESET);
                break;
        }
    } while(choice  != 4);
}

void search(AddressBook *addressBook,int x) //function to search contact

{
    if(x == 1)
    {
        char name[40];
        int count = 0;
        printf("Enter Name:");
        scanf("%[^\n]",name);
        for(int i = 0;i < addressBook->contactCount;  i++)
        {
            if(strcmp(name,addressBook->contacts[i].name) ==  0)//compare name
            {
                count++;
            printf(GREEN"%d. Conatct Matches...✅\n"RESET,count);
            printf("Name : \t\t%s\n",addressBook->contacts[i].name);
            printf("Phone no. : \t%s\n",addressBook->contacts[i].phone);
            printf("Mail ID : \t%s\n\n",addressBook->contacts[i].email);
            printf("******************************\n");
            }
        }
        if(count == 0)
        printf(RED" Name Not Found..❌\n"RESET);
    }
    else if(x == 2)
    {
        char phone[40];
        printf("Enter Number:");
        scanf("%[^\n]",phone);
        int count = 0;
        for(int i = 0;i < addressBook->contactCount; i++)
        {
            if(strcmp(phone,addressBook->contacts[i].phone) == 0) //compare phone
            {
                count++;
            printf("\n");
            printf(GREEN"%d. Contact Matches\n"RESET,count);
            printf("Name : \t\t%s\n",addressBook->contacts[i].name);
            printf("Phone no. : \t%s\n",addressBook->contacts[i].phone);
            printf("Mail ID : \t%s\n\n",addressBook->contacts[i].email);
            printf("******************************\n");
            }
        }
        if(count ==  0)
        printf(RED"Phone Number Not Found...❌\n"RESET);
    }
    else
    {
        char email[40];
        printf("Enter Mail ID:");
        scanf("%[^\n]",email);
        int count = 0;
        for(int i = 0;i < addressBook->contactCount; i++) //loop through contacts
        {
            if(strcmp(email,addressBook->contacts[i].email) == 0)//compare email
            {
                count++;
           
            printf(GREEN"%d.Contact Matches\n"RESET,count);
            printf("Name : \t\t%s\n",addressBook->contacts[i].name);
            printf("Phone no. : \t%s\n",addressBook->contacts[i].phone);
            printf("Mail ID : \t%s\n\n",addressBook->contacts[i].email);
            printf("******************************\n");
            }
        }
        if(count == 0) //if no matches found
        printf(RED"Email Not Found...❌\n"RESET);
    }
    
}


void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    listContacts(addressBook); // This prints all saved contacts so the user can choose which contact to edit.
    int ch,i;
    printf("Enter the index of contact you want to edit: ");
    scanf("%d",&ch); // Store the index of contact to be edited
    getchar();
    
    
    Contact new; // Temporary Contact structure to hold new details
    do
    {
        printf(ORANGE"EDIOT MENU:\n"RESET);
        printf(GREEN"************\n"RESET);
        printf(BLUE"1.Edit Name\n2.Edit Number\n3.Edit Mail ID\n4.Exit\n"RESET);
        printf(PINK"Enter your choice: "RESET);
        scanf("%d",&i);
        getchar();
    switch(i)
    {
        case 1:
             do 
            {
                printf("Enter Name :");
                scanf("%[^\n]",new.name);
                getchar();
                if(!validateName(new.name))// validate name
                    printf(RED"Invalid. Try again...🤝\n"RESET);
                if(!checkDuplicatename(new.name,addressBook))
                 printf(PINK"Name Already exists...🤦‍♂️\n"RESET);
            }
            while (!validateName(new.name) || !checkDuplicatename(new.name,addressBook));//repeat until valid name
            strcpy(addressBook->contacts[ch-1].name,new.name);// Store name to structure
            printf(GREEN"Name updated successfully...🤗\n"RESET);
             printf(YELLOW"Save before Main Menu exiting..👍\n"RESET);
             printf("\n");
            break;
        case 2:
            do 
            {
                printf("Enter Phone no. : ");
                scanf("%[^\n]",new.phone);
                getchar();
                if(!validatePhone(new.phone))// validate phone number
                    printf(RED"Invalid. Try again...🤝\n"RESET);
             if(!checkDuplicateno(new.phone,addressBook))//check duplicate phone number
                   printf(RED"Number Already exists...🤦‍♂️\n"RESET);
            }
            while (!validatePhone(new.phone) || !checkDuplicateno(new.phone,addressBook));//repeat until valid phone number
            strcpy(addressBook->contacts[ch-1].phone,new.phone);// Store phone to structure
            printf(GREEN"Phone number updated successfully...🤗\n"RESET);
             printf(YELLOW"Save before Main Menu exiting...👍\n"RESET);
             printf("\n");
            break;
        case 3:
            do 
            {
                printf("Enter Mail ID : ");
                scanf("%[^\n]",new.email);
                getchar();
                //getchar();
                if(!validateEmail(new.email))// validate email
                    printf(RED"Invalid. Try again...🤝\n"RESET);
            if(!checkDuplicatmail(new.email,addressBook))//check duplicate email
                  printf(RED"Mail Already exists...🤦‍♂️\n"RESET);
            }
            while (!validateEmail(new.email) || (!checkDuplicatmail(new.email,addressBook)));//repeat until valid email
                strcpy(addressBook->contacts[ch-1].email,new.email); // Store email to structure
                printf(GREEN"Email updated successfully...🤗\n"RESET);
                 printf(YELLOW"Save before Main Menu exiting...👍\n"RESET);
                    printf("\n");
            break;
            case 4:
                printf(YELLOW"Exiting Edit Menu...👋\n"RESET);
                printf("\n");
                break;
        default:
            printf(RED"Invalid Option...❌\n"RESET);
            printf("\n");
            break;
    }
    }
    while(i != 4);
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   listContacts(addressBook); // This prints all saved contacts so the user can choose which contact to delete.
     if(addressBook->contactCount == 0)// no contacts to delete
    {
        printf(RED"No contacts available to delete...😞\n"RESET);
        return;
    }
    
    int choice;
    do
    {
    
        printf(ORANGE"DELETE MENU:\n"RESET);
        printf(GREEN"*************\n"RESET);
        printf(BLUE"1.Delete by Name\n2.Delete by Phone Nmber\n3.Delete by Email-Id\n4.Exit\n"RESET);
        printf(PINK"Enter your choice: "RESET);
        scanf("%d",&choice);
        getchar();
    
        switch (choice)
        {
            case 1:
            
            {
                char name[50];
                do
                {
                    printf("Enter the name to delete contact : ");
                    scanf("%[^\n]", name); //read name from user
                    getchar();
                }while(!validateName(name));// validate once

                int index = -1,count = 0;

                // search that name
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)//compare name
                    {
                        index = i;
                        count++;// count matches
                    }
                } 
                if(count > 1) //  same name multiple with contacts 
                    {
                        printf(RED"Multiple contacts found with the same name '%s'🤧\n"RESET, name);
                        printf(YELLOW"Please delete by Phone Number or Email ID...🤝\n"RESET);
                        break; //exit
                    }
                else if(index == -1)
                    {
                        printf(RED"Name not found...❌\n"RESET);//name not found
                        break; //exit
                    }
             else
                {
                    // shift contacts left
                    for(int i = index; i < addressBook->contactCount - 1; i++) //shift left
                    {
                        strcpy(addressBook->contacts[i].name,  addressBook->contacts[i + 1].name); //shift name
                        strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);//shift phone

                        strcpy(addressBook->contacts[i].email,  addressBook->contacts[i + 1].email);//shift email
                    }

                    addressBook->contactCount--; // decrement contact count

                    printf(BLUE"Contact deleted successfully...🫠\n"RESET);
                    break;
                }
            }

            case 2:
            
                char phone[15];
                do
                {
                    printf("Enter the phone number to delete contact : ");
                    scanf("%s", phone);//read phone number from user
                    
                }while(!validatePhone(phone));// validate once



                int index = -1;

                // search that phone number
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        index = i;
                        break;
                    }
                } 
                if(index == -1)
                {
                    printf(RED"Phone number not found...❌\n"RESET);//phone number not found
                    break; //exit
                }

                // shift contacts left
                for(int i = index; i < addressBook->contactCount - 1; i++)
                {
                    strcpy(addressBook->contacts[i].name,  addressBook->contacts[i + 1].name); //shift name
                    strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);//shift phone

                    strcpy(addressBook->contacts[i].email,  addressBook->contacts[i + 1].email);//shift email
                }

                addressBook->contactCount--; //decrement contact count

                printf(YELLOW"Contact deleted successfully...🫠\n"RESET);
                        break;


            case 3:
                {

                    
                        char email[50];
                        do
                        {
                            printf("Enter the email to delete contact : ");
                            scanf("%s", email);//read email from user
                        }while(!validateEmail(email));// validate once

                        int index = -1;
                        // search that email
                        for(int i = 0; i < addressBook->contactCount; i++)
                        {
                            if(strcmp(addressBook->contacts[i].email, email) == 0)
                            {
                                index = i;// found
                                break;
                            }
                        }
                        if(index == -1) // email not found
                        {
                            printf(RED"Email not found...❌\n"RESET);//email not found
                            break;
                        }
                        // shift contacts left
                        for(int i = index; i < addressBook->contactCount - 1; i++)
                        {
                            strcpy(addressBook->contacts[i].name,  addressBook->contacts[i + 1].name);
                            strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);
                            strcpy(addressBook->contacts[i].email,  addressBook->contacts[i + 1].email);
                        }
                        addressBook->contactCount--;
                        printf(PINK"Contact deleted successfully...🫠\n"RESET);
                        break;
                }
            case 4:
                printf(YELLOW"Exiting Delete Menu...👋!\n"RESET);
                break;  
            default:
                printf(RED"Invalid Option...🤧\n"RESET);    
                break;
        }

    }while(choice != 4);
}



   
    
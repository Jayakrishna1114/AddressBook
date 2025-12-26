#include<stdio.h>
#include<string.h>
#include "validate.h"

                                  /*NAME*/

    int validateName(char name[]) //funcation Definition to validate name
    {
        int i = 0;
        int flag = 1;
        while(name[i] != '\0') //goes through each character until reaches null character
        {
            if((name[i] == ' ' && name[i+1] ==  ' ') || (name[i] == '.' && name[i+1] ==  '.'))
            {
                flag = 0; // Failure for consecutive spaces or dots
                break;
            } 
            
            if((name[i] >= 'A' && name[i] <= 'Z') || 
            (name[i] >= 'a' && name[i] <= 'z') ||
             name[i] == ' ' || name[i] == '.')
            // Check for alphabetic characters and space
            {
                flag = 1; // Success
            }
            else
            {
                flag = 0; // Failure
                
                break;
            }
            i++;  
        }  
        return flag;
   }

                                     /*PHONE*/
    int validatePhone(char phone[]) //function Definition to validate phone number
    {
         int i = 0;
         int flag = 1;
         int len = strlen(phone);
         while(phone[i] != '\0') //goes through each character until reaches null character
         {   
            if(len != 10) // Check for length of phone number
            {
                flag = 0; // Failure
                return 0; // Failure
            } 
            //  if(!(phone[i] >= '0' && phone[i] <= '9'))
              if(phone[i] < '0' || phone[i] > '9') // Check for non-numeric characters
              {
                flag = 0; // Failure
              
                return 0; // Failure
              }
              else
              {
                flag = 1; // Success
              } 
              i++; // increment i value and Move to the next character
         }
         return flag;
         
    }
                                        /*EMAIL*/ 

   int validateEmail(char *email)//fun defination for email.id
{
    int len = strlen(email);//length of mail
    int j = 0,k,count = 0;
    if((email[0] >='0' && email[0] <='9')|| email[0] == '@') //cheks for 0 to 9 or @
    {
        return 0;//false
    }
    for(int i=1;i < len;i++)
    {
        if(email[i]=='@')//checking two times @
        {
            count++;
            k=i;
        }
    }
    if(count != 1)// zero or more then 1 time is @ break
    {
        return 0;
    }

    if(!(email[k+1] >='a' && email[k+1] <='z')) //checks lower case characters
    {
        return 0;
    }
   
    
    if (len < 4 || strcmp(email + len - 4, ".com") != 0)//email + len - 4  ----> points to " .com"
    {
        return 0;
    }
    
    //while(j < len-4)//len-4 means .com was not checking
    while (j < len)//
    {
        
        if((email[j] >='a' && email[j] <= 'z') ||//only lower case
        (email[j] >= '0' && email[j] <= '9') ||//check digits
           email[j] == '.' || email[j] == '_'  || email[j] == '@')//check dot or underscore
        {
            j++;
            continue;//its true goto next itteration
        }
        else
        return 0;//false
    }
    return 1;//true
}
    
int checkDuplicatename(char name[],AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(name,addressBook->contacts[i].name)==0)
        return 0;
    }
    return 1;
}

int checkDuplicateno(char phone[],AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone)==0)
        return 0;
    }
    return 1;
}
int checkDuplicatmail(char email[],AddressBook *addressBook)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(email,addressBook->contacts[i].email)==0)
        return 0;
    }
    return 1;
}
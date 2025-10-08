#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
extern int arr[MAX_CONTACTS];
extern int count;
void is_valid_name(AddressBook * addressBook, char *name)
{
    int flag;
    do
    {
        flag=0;
        printf("Enter the name:");
        getchar();
        scanf("%[^\n]",name); 
        for(int i=0;name[i];i++)
        {
            if(!(isalpha(name[i]) || name[i]==' '))
            {
                flag=1;
                printf("\nEntered name is Invalid\n""Please enter the Valid Name\n");
                break;
            }
        }
    } while (flag!=0);

}
void is_valid_phone(AddressBook * addressBook,char *phone )
{
    int flag;
    do
    {
        flag=0;
        printf("Enter the Phone Number: ");
        getchar();
        scanf("%[^\n]",phone);
        if((strlen(phone)<10))
        {
            flag=1;
            printf("Entered Mobile number is insufficient\n");
        }
        else if((strlen(phone)>10))
        {
            flag=1;
            printf("Entered Mobile number is more than required\n");
        }
        else
        {
          for(int i=0;phone[i];i++)
          {
            if(!(isdigit(phone[i])))
            {
              flag=1;
              printf("Enter the valid Phone number\n");
              break;
            }
          }
          for(int i=0;i<addressBook->contactCount;i++)
          {
            if((strcmp(phone,addressBook->contacts[i].phone)==0))
            {
                flag=1;
                printf("Entered Mobile Number is already Exists\n");
                break;
            }
          }
        }
        
    } while (flag!=0);
}
void is_valid_mail(AddressBook * addressBook,char * mail)
{
    int flag;
    do
    {
        flag=0;
        printf("Enter the mail: ");
        getchar();
        scanf("%[^\n]",mail);
        char *a=strchr(mail,'@');
        char *b=strstr(mail,".com");
        if((a==NULL) || (b==NULL))
        {
            flag=1;
            printf("@ and .com Should be mandatory\n");
        }
        else{
             if((!isalnum(*(a-1)) || (!isalnum(*(b-1)))))
             {
                flag=1;
                printf("Before @ and .com there should be alphanumeric character\n");
             }
           }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if((strcmp(mail,addressBook->contacts[i].email)==0))
            {
                flag=1;
                printf("Entered Mail is already Exists\n");
                break;
            }
        }
    } while (flag!=0);
}
void search_by_name(AddressBook* addressBook,char * search_name)
{
    int found=0;
    count=0;
    printf("Enter the name to search: ");
    scanf(" %[^\n]",search_name);
    printf("%-5s %-15s %-17s %-20s\n","S.no","Name","PhoneNumber","Email");
    for(int i=0;i<addressBook->contactCount;i++)
      {
        if(strcmp(search_name,addressBook->contacts[i].name)==0)
        {
            
            printf("%-5d ",count+1);
            printf("%-15s ",addressBook->contacts[i].name);
            printf("%-17s ",addressBook->contacts[i].phone);
            printf("%-20s \n",addressBook->contacts[i].email);
            found=1;
            arr[count]=i;
            count++;
        }
      }
        if(found==0)
          {
            printf("Contact Not found\n");
          }
}
void search_by_number(AddressBook* addressBook,char *search_phone)
{
    int found1=0;
    count=0;
    printf("Enter the Number to search:");
    scanf(" %s",search_phone);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(search_phone,addressBook->contacts[i].phone)==0)
        {
          printf("%-5s %-20s %-17s %-20s","S.no","Name","PhoneNumber","Email\n");
          printf("%-5d ",i);
          printf("%-20s",addressBook->contacts[i].name);
          printf("%-17s",addressBook->contacts[i].phone);
          printf("%-20s",addressBook->contacts[i].email);
          printf("\n");
          found1=1;
          arr[count]=i;
          count++;
        }
    }
       if(found1==0)
       {
        printf("Contact not found\n");
       }
}
void search_by_mail(AddressBook *addressBook,char* search_mail)
{
    int found2=0;
    count=0;
    printf("Enter the mail to search:");
    scanf(" %[^\n]",search_mail);
    for(int i=0;i<addressBook->contactCount;i++)
    {
    if(strcmp(search_mail,addressBook->contacts[i].email)==0)
     {
       printf("%-5s %-20s %-17s %-20s","S.no","Name","PhoneNumber","Email\n");
       printf("%-5d ",i);
       printf("%-20s ",addressBook->contacts[i].name);
       printf("%-17s ",addressBook->contacts[i].phone);
       printf("%-20s ",addressBook->contacts[i].email);
       printf("\n");
       found2=1;
       arr[count]=i;
       count++;
     }
    
    }
     if(found2==0)
     {
      printf("Contact not found\n");
     }
}
    
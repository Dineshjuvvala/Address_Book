#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
int arr[MAX_CONTACTS];
int count;
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts b-ased on the chosen criteria
    printf("%-4s %-15s %-17s %-20s","S.no","Name","PhoneNumber","Email");
    printf("\n---------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-4d ",i+1);
        printf("%-15s ",addressBook->contacts[i].name);
        printf("%-17s ",addressBook->contacts[i].phone);
        printf("%-20s\n",addressBook->contacts[i].email);
    }
 
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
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
    is_valid_name(addressBook,name);
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    //to check mobile number
    char phone[20];
    is_valid_phone(addressBook,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);

    //To create Email
    char mail[50];
    is_valid_mail(addressBook,mail);
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
    addressBook->contactCount++; 
    printf("Contact added succefully\n"); 
}

void searchContact(AddressBook *addressBook) 
{
    int choice1=0;
        printf("1.Search by Name:\n");
        printf("2.Search by Mobile Number:\n");
        printf("3.Search by Email:\n");
        printf("Please select the choice: ");
        getchar();
        scanf("%d",&choice1);
        switch (choice1)
        {
        case 1:char search_name[20];
               search_by_name(addressBook,search_name);
               break;
        case 2:char search_phone[20];
               search_by_number(addressBook,search_phone);
               break;
        case 3:char search_mail[30];
               search_by_mail(addressBook,search_mail);
               break;
        default:printf("Invalid Input\n");
               count= -1;
               break;
               return;
        }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    searchContact(addressBook);
    if(count == -1)
    {
        return;
    }
    if(count==0)
    {
        printf("No contact found\n");
        return;
    }
    int s_no;
    if(count>1)
    {
        printf("Multiple contacts found choose serial number to edit contact\n");
        scanf("%d",&s_no);
    }
    if(s_no>count)
    {
        printf("Invalid Serial number\n");
        return;
    }
    int choice2=0;
    printf("Choose options to edit\n");
    printf("1.Edit Name\n");
    printf("2.Edit Mobile Number\n");
    printf("3.Edit Email\n");
    printf("Enter the choice: ");
    scanf(" %d",&choice2);
    switch(choice2)
    {
        case 1:char new_name[20];
               is_valid_name(addressBook,new_name);
               strcpy(addressBook->contacts[arr[s_no-1]].name,new_name);
               printf("Name Updated Successfully...\n");
               break;
        case 2:char new_num[20];
               is_valid_phone(addressBook,new_num);
               strcpy(addressBook->contacts[arr[s_no-1]].phone,new_num);
               printf("Number Updated Successfully...\n");
               break;
        case 3:char new_mail[30];
               is_valid_mail(addressBook,new_mail);
               strcpy(addressBook->contacts[arr[s_no-1]].email,new_mail);
               printf("Mail Updated Successfully...\n");
               break;
        default:printf("Invalid Input\n");
                break;
    }
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    searchContact(addressBook);
    if(count == -1)
    {
        return;
    }
    if(count==0)
    {
        printf("No contact found\n");
        return;
    }
    int s_no=1;
    if(count>1)
    {
        printf("Multiple contacts found choose contact to delete contact: ");
        scanf(" %d",&s_no);
    }
    int del=arr[s_no-1];
    for(int i=del;i<addressBook->contactCount-1;i++)
    {
        strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
        strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
        strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
    }
    printf("Contact deleted successfully...");
    addressBook->contactCount--; 

}

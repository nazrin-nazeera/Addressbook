#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    printf("\n==============================================================\n");
    printf("        LIST OF CONTACTS IN YOUR ADDRESSBOOK : %d\n", addressBook->contactCount);
    printf("==============================================================\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("Name       : %s\n",addressBook->contacts[i].name);
        printf("Phone      : %s\n",addressBook->contacts[i].phone);
        printf("Email Id   : %s\n",addressBook->contacts[i].email);
        printf("____________________________________________________________\n");
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void createContact(AddressBook *addressBook)
{
    int flag;
    printf("Enter name: ");
    do
    {
        flag=0;
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);
        flag=validate_name(addressBook->contacts[addressBook->contactCount].name);
        if(flag==0)
        {
            printf("The entered name is not valid\nPlease enter the correct name : ");
        }
    }while(flag==0);
    
    printf("Enter phone: ");
    do
    {
        flag=0;
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].phone);
        flag=validate_phone(addressBook->contacts[addressBook->contactCount].phone,addressBook);
        if(flag == 1)
        {
            printf("The entered phone number should have only 10 digits\nPlease enter the 10 digits number : ");
        }
        if(flag == 2)
        {
            printf("The entered number is containing non digit characters\nplease enter the proper 10 digit number : ");
        }
        if(flag == 3)
        {
            printf("The entered number is already present\nplease enter the unique number : ");
        }
    }while(flag != 0);

    printf("Enter the Email id : ");
    do
    {
        flag = 0;
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);
        flag = validate_email(addressBook->contacts[addressBook->contactCount].email, addressBook);

        if(flag == 1)
        {
            printf("The entered email does not have @,please enter a valid email : ");
        }
        if(flag == 2)
        {
            printf("The entered email does not have . after @,please enter a valid email : ");
        }
        if(flag == 3)
        {
            printf("There should be at least one character between @ and .,please enter a valid email : ");
        }
        if(flag == 4)
        {
            printf("There should be at least one character after .,please enter a valid email : ");
        }
        if(flag == 5)
        {
            printf("The entered email id is already present,please enter a unique email : ");
        }

    }while(flag != 0);
            

    addressBook->contactCount++;

    printf("---------------------------------------------------\n");
    printf("Contact added successfully!\n");
    printf("---------------------------------------------------\n");
}
void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int option,flag;
    printf("Search by\n");
    printf("1. Name\n");
    printf("2. Mobile number\n");
    printf("3. E-mail\n");
    printf("Enter your choice of search : ");
    scanf("%d", &option);
    int res;
    int index=-1;
    switch(option)
    {
        case 1: 
        {
            char searchName[50];
            printf("Enter the name to search: ");
            do
            {
                flag=0;
                scanf(" %[^\n]", searchName);
                flag=validate_name(searchName);
                if(flag)
                {

                    res = Search_name(searchName, addressBook,&index);

                    if(res == 0)
                    {
                        printf("Contact not found\n");
                    }
                    else if(res==1)
                    {
                        printf("The contact has found successfully\n");
                    }
                    else
                    {
                        printf("Multiple contact for the name is found \n");
                    }
                }
                else
                {
                    printf("Invalid Name, Enter the correct name : ");
                }
            }while(flag==0);
            break;
        }
        case 2:
        {
            char searchphone[20];
            printf("Enter the phone number to search: ");
            do
            {
                scanf(" %[^\n]", searchphone);
                flag = validate_phone(searchphone, addressBook);

                if(flag == 1)
                {
                    printf("The entered phone number should have only 10 digits,Please enter the 10 digits number : \n");
                }
                else if(flag == 2)
                {
                    printf("The entered number is containing non digit characters,please enter the proper 10 digit number : \n");
                }
                else if(flag == 3)
                {
                    flag = 0;
                }
            } while(flag != 0);

            res = Search_phone(searchphone, addressBook, &index);
            if(res == 0)
            {
                printf("Contact not found\n");
            }
            else if(res==1)
            {
                printf("Contact has found successfully\n");
            }
            break;
        }
        case 3:
        {
            char searchemail[50];
            printf("Enter the email to search: ");
            do
            {
                scanf(" %[^\n]", searchemail);
                flag = validate_email(searchemail, addressBook);
                if(flag == 1)
                {
                    printf("The entered email does not have @,please enter a valid email : \n");
                }
                else if(flag == 2)
                {
                    printf("The entered email does not have . after @, please enter a valid email : \n");
                }
                else if(flag == 3)
                {
                    printf("There should be at least one character between @ and .,please enter a valid email : \n");
                }
                else if(flag == 4)
                {
                    printf("There should be at least one character after .,please enter a valid email : \n");
                }
                else if(flag == 5)
                {
                    flag = 0;
                }
            } while(flag != 0);
            res = Search_email(searchemail, addressBook, &index);
            if(res == 0)
            {
                printf("Contact not found\n");
            }
            else if(res==1)
            {
                printf("Contact has found successfully\n");
            }
            break;
        }
        default :
            printf("The entered option is incorrect\n");
        
    }
}
void editContact(AddressBook *addressBook)
{
    int option,flag;
    int index = -1, ret = 0;
    printf("Search by\n");
    printf("1. Name\n");
    printf("2. Mobile number\n");
    printf("3. E-mail\n");
    printf("Enter your choice of search to edit: ");
    scanf("%d", &option);
    switch(option)
    {
        case 1:
        {
            char name[50];
            printf("Enter the name to search: ");
            do
            {
                flag=0;
                scanf(" %[^\n]",name);
                flag=validate_name(name);
                if (flag == 0)
                {
                    printf("The entered name is not valid, Please enter the correct name : ");
                }
            }while (flag == 0);
            ret = Search_name(name,addressBook,&index);
            break;
        }
        case 2:
        {
            char phone[20];
            printf("Enter the phone number to search: ");
            do
            {
                scanf(" %[^\n]", phone);
                flag = validate_phone(phone, addressBook);
                if(flag == 1)
                {
                    printf("The entered phone number should have only 10 digits,Please enter the 10 digits number : \n");
                }
                else if(flag == 2)
                {
                    printf("The entered number is containing non digit characters,please enter the proper 10 digit number : \n");
                }
                else if(flag == 3)
                {
                    flag = 0;
                }
            } while(flag != 0);
            ret = Search_phone(phone,addressBook,&index);
            break;
        }
        case 3:
        {
            char email[50];
            printf("Enter the email to search: ");
            do
            {
                scanf(" %[^\n]", email);
                flag = validate_email(email, addressBook);
                if(flag == 1)
                {
                    printf("The entered email does not have @,please enter a valid email : \n");
                }
                else if(flag == 2)
                {
                    printf("The entered email does not have . after @, please enter a valid email : \n");
                }
                else if(flag == 3)
                {
                    printf("There should be at least one character between @ and .,please enter a valid email : \n");
                }
                else if(flag == 4)
                {
                    printf("There should be at least one character after .,please enter a valid email : \n");
                }
                else if(flag == 5)
                {
                    flag = 0;
                }
            } while(flag != 0);
            ret = Search_email(email,addressBook,&index);
            break;
            
        }
        default :
            printf("The entered option is incorrect\n");
    }

    if(ret==0)
    {
        printf("contact not found\n");
        return;
    }
    if(ret>=2)
    {
        printf("Multiple contacts are with same name, can you enter the given mobile number to confirm : ");
        char originalPhone[20];
        scanf(" %[^\n]", originalPhone);

        int phoneindex = -1;
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, originalPhone) == 0)
            {
                phoneindex = i;
                break;
            }
        }

        if(phoneindex == -1)
        {
            printf("No contact with that phone number\n");
            printf("----------------------------------------------------\n");
            return;
        }
        index =phoneindex;
        ret = 1; 
    }
    if(ret==1)
    {
        int opt;
        printf("select the option which you want to edit : \n");
        printf("1. Name\n");
        printf("2. Mobile number\n");
        printf("3. E-mail\n");
        printf("Enter the option : ");
        scanf("%d",&opt);
        switch(opt)
        {
            case 1:
            {
                char name[50];
                int flag;
                printf("Enter the name to edit : ");
                do
                {
                    scanf(" %[^\n]",name);
                    flag=validate_name(name);
                    if(flag==0)
                    {
                        printf("The entered name is not valid\nPlease enter the correct name : ");
                    }
                }while(flag==0);
                strcpy(addressBook->contacts[index].name,name);
                printf("Name updated successfully\n");
                printf("----------------------------------------------------\n");
                break;
            }
            case 2:
            {
                char phone[20];
                int flag;
                printf("Enter the phone to edit : ");
                scanf(" %[^\n]", phone);
                if (strcmp(phone, addressBook->contacts[index].phone) == 0)
                {
                    printf("Phone number entered is same ,no updates needed\n");
                    printf("----------------------------------------------------\n");
                }
                else
                {
                    do
                    {
                        flag = validate_phone(phone, addressBook);
                        if (flag == 1)
                        {
                            printf("The entered phone number should have only 10 digits\nPlease enter the 10 digits number : ");
                            scanf(" %[^\n]", phone);
                        }
                        else if (flag == 2)
                        {
                            printf("The entered number is containing non digit characters\nplease enter the proper 10 digit number : ");
                            scanf(" %[^\n]", phone);
                        }
                        else if (flag == 3)
                        {
                            printf("The entered number is already present\nplease enter the unique number : ");
                            scanf(" %[^\n]", phone);
                        }
                    } while(flag!= 0);
                    strcpy(addressBook->contacts[index].phone, phone);
                    printf("Phone number updated successfully\n");
                    printf("----------------------------------------------------\n");
                }
                break;
            }
            case 3:
            {
                char email[50];
                int flag;
                printf("Enter the email to edit : ");
                scanf(" %[^\n]", email);
                if (strcmp(email, addressBook->contacts[index].email) == 0)
                {
                    printf("Email entered is already same\n");
                    printf("----------------------------------------------------\n");
                }
                else
                {
                    do
                    {
                        flag = validate_email(email, addressBook);
                        if(flag == 1)
                        {
                            printf("The entered email does not have @,please enter a valid email : ");
                            scanf(" %[^\n]", email);
                        }
                        else if(flag == 2)
                        {
                            printf("The entered email does not have . after @,please enter a valid email : ");
                            scanf(" %[^\n]", email);
                        }
                        else if(flag == 3)
                        {
                            printf("There should be at least one character between @ and .,please enter a valid email : ");
                            scanf(" %[^\n]", email);
                        }
                        else if(flag == 4)
                        {
                            printf("There should be at least one character after .,please enter a valid email : ");
                            scanf(" %[^\n]", email);
                        }
                        else if(flag == 5)
                        {
                            printf("The entered email id is already present,please enter a unique email : ");
                            scanf(" %[^\n]", email);
                        }
                    } while(flag!= 0);
                    strcpy(addressBook->contacts[index].email, email);
                    printf("Email updated successfully\n");
                    printf("----------------------------------------------------\n");
                }
                break;
            }
            default :
                printf("The entered option is incorrect\n");
        }

    }
}
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int option;
    int index =-1,ret=0,dflag;
    printf("Search by\n");
    printf("1. Name\n");
    printf("2. Mobile number\n");
    printf("3. E-mail\n");
    printf("Enter your choice of search to delete: ");
    scanf("%d", &option);
    switch(option)
    {
        case 1:
        {
            char name[50];
            dflag=0;
            printf("Enter the name to search : ");
            do
            {
                scanf(" %[^\n]", name);
                dflag = validate_name(name);
                if (dflag == 0)
                {
                    printf("The entered name is not valid, Please enter the correct name : ");
                }
            } while (dflag == 0);
            ret = Search_name(name, addressBook, &index);
            break;
        }
        case 2:
        {
            char phone[20];
            printf("Enter the phone number to search: ");
            do
            {
                scanf(" %[^\n]", phone);
                dflag = validate_phone(phone,addressBook);
                if(dflag==1)
                {
                    printf("The entered phone number should have only 10 digits,Please enter the 10 digits number : \n");
                }
                else if(dflag==2)
                {
                    printf("The entered number is containing non digit characters,please enter the proper 10 digit number : \n");
                }
                else if(dflag==3)
                {
                    dflag = 0;
                }
            }while(dflag!=0);
            ret = Search_phone(phone,addressBook,&index);
            break;
        }
        case 3:
        {
            char email[50];
            dflag=0;
            printf("Enter the email to search : ");
            do
            {
                scanf(" %[^\n]", email);
                dflag = validate_email(email, addressBook);
                if(dflag==1)
                {
                    printf("The entered email does not have @,please enter a valid email : ");
                }
                else if(dflag==2)
                {
                    printf("The entered email does not have . after @,please enter a valid email : ");
                }
                else if(dflag==3)
                {
                    printf("There should be at least one character between @ and .,please enter a valid email : ");
                }
                else if(dflag==4)
                {
                    printf("There should be at least one character after .,please enter a valid email : ");
                }
                else if(dflag==5)
                {
                    dflag = 0;
                }
            } while(dflag != 0);
            ret = Search_email(email, addressBook, &index);
            break;
        }
        default :
            printf("The entered option is incorrect\n");
    }
    if(ret==0)
    {
        printf("contact not found\n");
        return;
    }
    if(ret==1)
    {
        char opt;
        printf("Do you want to delete the contact(y/n) : ");
        scanf(" %c",&opt);
        if(opt=='y' || opt=='Y')
        {
            for(int i = index;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];//overwrite
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully.\n");
            printf("----------------------------------------------------------------\n");
        }
        else
        {
            printf("Contact not deleted.\n");
            return;
        }
    }
    else if(ret>=2)
    {
        printf("Multiple contacts with same name, pls enter the mobile number to confirm : ");
        char confirmPhone[20];
        scanf(" %[^\n]", confirmPhone);

        int deleteIndex = -1;
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, confirmPhone) == 0)
            {
                deleteIndex = i;
                break;
            }
        }
        if(deleteIndex == -1)
        {
            printf("No contact with that phone number\n");
            return;
        }
        char opt;
        printf("Do you want to delete the contact(y/n) : ");
        scanf(" %c",&opt);
        if(opt=='y' || opt=='Y')
        {
            for(int i = deleteIndex; i<addressBook->contactCount-1; i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully\n");
        }
        else
        {
            printf("Contact not deleted.\n");
            return;
        }

    }
}
int validate_name(char* str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if(!((str[i]>='A' && str[i]<='Z')||(str[i]>='a' && str[i]<='z')||(str[i]==' ')))
        {
            return 0;
        }
    }
    return 1;
}
int validate_phone(char *phone, AddressBook *addressBook)
{
    if (strlen(phone) != 10)
    {
        return 1;
    }

    for (int i = 0; i < 10; i++)
    {
        if (!(phone[i] >= '0' && phone[i] <= '9'))
        {
            return 2;
        }
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            return 3;
        }
    }

    return 0;
}
int validate_email(char* email, AddressBook* addressBook)
{
    int at = 0;   
    int i, j;

    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
        {
            at = 1;
            break;
        }
    }
    if (at == 0)
    {
        return 1;
    }

    int dot = 0;
    for (j = i + 1; email[j] != '\0'; j++)
    {
        if (email[j] == '.')
        {
            dot = 1;
            break;
        }
    }
    if (dot == 0)
    {
        return 2;
    }

    if (j - i <= 1)
    {
        return 3;
    }

    if (email[j + 1] == '\0')
    {
        return 4;
    }

    for (int k = 0; k < addressBook->contactCount; k++)
    {
        if (strcmp(addressBook->contacts[k].email, email) == 0)
        {
            return 5;
        }
    }

    return 0;
}
int Search_name(char* str,AddressBook* addressBook,int* index)
{
    int count = 0;
    int arr[10];
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,str)==0)
        {
            arr[count] = i;
            count++;
        }
    }
    if(count == 0)
    {
        printf("-----------------------------------------------------------------\n");
        return 0;
    }
    else if(count == 1)
    {
        *index = arr[0];
        printf("-----------------------------------------------------------------\n");
        printf("Name          : %s\n",addressBook->contacts[arr[0]].name);
        printf("Mobile number : %s\n",addressBook->contacts[arr[0]].phone);
        printf("Email Id     : %s\n",addressBook->contacts[arr[0]].email);
        printf("-----------------------------------------------------------------\n");
        return 1;
    }
    else
    {
        for(int i=0;i<count;i++)
        {
            printf("----------------------------------------------------\n");
            printf("%d\n", i+1);
            printf("Name          : %s\n",addressBook->contacts[arr[i]].name);
            printf("Mobile number : %s\n",addressBook->contacts[arr[i]].phone);
            printf("Email Id     : %s\n",addressBook->contacts[arr[i]].email);
            
        }
        printf("----------------------------------------------------\n");
        return count;
    }
}
int Search_phone(char* str,AddressBook* addressBook,int* index)
{
    int count = 0;
    int arr[10];
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,str)==0)
        {
            *index = i;            
            arr[count] = i;
            count++;
        }
    }
    if(count == 0)
    {
        printf("----------------------------------------------------\n");
        return 0;
    }
    else if(count == 1)
    {
        printf("----------------------------------------------------\n");
        printf("Name          : %s\n",addressBook->contacts[arr[0]].name);
        printf("Mobile number : %s\n",addressBook->contacts[arr[0]].phone);
        printf("Email Id     : %s\n",addressBook->contacts[arr[0]].email);
        printf("----------------------------------------------------\n");
        return 1;
    }
    else
    {
        for(int i=0;i<count;i++)
        {
            printf("----------------------------------------------------\n");

            printf("%d\n", i+1);
            printf("Name          : %s\n",addressBook->contacts[arr[i]].name);
            printf("Mobile number : %s\n",addressBook->contacts[arr[i]].phone);
            printf("Email Id     : %s\n",addressBook->contacts[arr[i]].email);
            
        }
        printf("----------------------------------------------------\n");
        return count;
    }
}
int Search_email(char* str,AddressBook* addressBook,int* index)
{
    int count = 0;
    int arr[10];
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,str)==0)
        {
            *index =i;
            arr[count] = i;
            count++;
        }
    }
    if(count == 0)
    {
        printf("----------------------------------------------------\n");
        return 0;
    }
    else if(count == 1)
    {
        printf("----------------------------------------------------\n");
        printf("Name          : %s\n",addressBook->contacts[arr[0]].name);
        printf("Mobile number : %s\n",addressBook->contacts[arr[0]].phone);
        printf("Email Id     : %s\n",addressBook->contacts[arr[0]].email);
        printf("----------------------------------------------------\n");
        return 1;
    }
    else
    {
        for(int i=0;i<count;i++)
        {
            printf("----------------------------------------------------\n");
            printf("%d\n", i+1);
            printf("Name          : %s\n",addressBook->contacts[arr[i]].name);
            printf("Mobile number : %s\n",addressBook->contacts[arr[i]].phone);
            printf("Email Id     : %s\n",addressBook->contacts[arr[i]].email);
            
        }
        printf("----------------------------------------------------\n");
        return count;
    }
}

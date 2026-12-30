#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"


void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    printf("Name,phone,email\n");
    printf("Count => %d\n",addressBook->contactCount);
    if(addressBook->contactCount==0)
    {
        printf("No contacts are present.\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%s,",addressBook->contacts[i].name);
        printf("%s,",addressBook->contacts[i].phone);
        printf("%s,",addressBook->contacts[i].email);
	printf("%s,",addressBook->contacts[i].addr);
        printf("\n");

    }
  
}

void initialize(AddressBook *addressBook)
 {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
 }
void saveAndExit(AddressBook *addressBook)
 {
    saveContactsToFile(addressBook); // Save contacts to file

    exit(EXIT_SUCCESS); // Exit the program
}
//mail validation;
int is_email_unique(AddressBook *addressBook, char *email)// unique mail validation;
 {
    for (int i = 0; i < addressBook->contactCount; i++)
     {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
         {
            return 0;
        }
    }
    return 1; 
}
int myemail_valid(AddressBook *addressBook, char *email)
{
    char *atsymbol=strchr(email,'@');
    char *dotcom=strstr(email,".com");
    if(!atsymbol||atsymbol==email)//check if @ exists and it is nt the 1st character;
    {
        return 0;
    }
    if(!dotcom||dotcom<atsymbol)//check if .com exits and it comes after @ ;
    {
        return 0;
    }
    if(strcmp(dotcom,".com")!=0)// check if .com is at end;
    {
        return 0;
    }
    if(!is_email_unique(addressBook,email)) //unique mail;
    {
        printf("Email ID already exists in the address book.\n");
        return 0;
    }

    
    return 1;
}
int isunique(AddressBook *addressBook,char *phone)//unique phone validation;
{
    
    for (int i = 0; i < addressBook->contactCount; i++)
     {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
         {
            return 0;
        }
    }
    return 1; 
}
// phone number validitation;

int myphone_valid(AddressBook *addressBook, char *phone)
{
    
    // checking num has 10 digits or not
    int phone_len=strlen(phone);
    if(phone_len!=10)
    {
        return 0;
    }
    else
    {
    //checking it contains only digits
    for(int i=0;i<phone_len;i++)
    {
        if(!(isdigit(phone[i])))
        {
            return 0;
        }
    }
    if (!isunique(addressBook,phone))
     {
       printf("Phone number digits must be unique.\n");
       return 0;
     }
    }
    return 1;
}
// name validation
int is_alpha(char ch)
{
    return(ch>='A'&&ch<='Z'||ch>='a'&&ch<='z');
}
int myname_valid(AddressBook *addressBook, const char *name)
{
    int len=strlen(name);//name cannot be empty;
    if(len==0)
    {
        printf("Name cannot be empty.\n");
        return 0;
    }
    for(int i=0;i<len;i++)//only it contains letter;
    {
        if(!(is_alpha(name[i])||name[i]==' '))
        {
            return 0;
        }
    }
    return 1;
}
int myaddressvalid(AddressBook *addressBook,char * addr)
{
	int len=strlen(addr);
	if(len>256)
	{
		printf("error it should not execed more than 256\n");
		return 0;
	}
	return 1;
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[20],phone[20],email[50],addr[256];
    name:
    printf("Enter the name :\n");
    scanf(" %[^\n]",name);
    if(myname_valid(addressBook,name))// name fun call
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    }
    else
    {
        printf("Error\n");
        goto name;

    }
    getchar();
    phone:
    printf("Enter the phone num :\n");
    scanf(" %[^\n]",phone);
    if(myphone_valid(addressBook,phone))//phone fun call;
    {
         strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);

    }
    else
    {
        printf("Error\n");
        goto phone;
    }
    email:
    printf("Enter the email : \n");
    scanf(" %[^\n]",email);
    if(myemail_valid(addressBook,email))// email fun call;
    {
        strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    }
    else
    {
        printf("Error\n");
        goto email;

    }
    getchar();
addr:
    printf("enter the address\n");
    scanf("%[^\n]",addr);
    if(myaddressvalid(addressBook,addr))
    {
	    strcpy(addressBook->contacts[addressBook->contactCount].addr,addr);
    }
    else
    {
	    printf("error\n");
	    goto addr;
    }
    addressBook->contactCount++;
    //exit();
    
}
int searchbyemail(AddressBook *addressBook,char *email)// search by mail 
{
    email:
    printf("Enter the mail to search\n");
    scanf(" %[^\n]",email);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            printf("Contact Found:\n");
            printf("Name=%s,",addressBook->contacts[i].name);
            printf("phone=%s,",addressBook->contacts[i].phone);
            printf("Email=%s,",addressBook->contacts[i].email);
	    printf("ADDRESS=%s,",addressBook->contacts[i].addr);
            printf("\n");
           return 0;
          
        }
    }
    printf("No contact found\n");
    goto email;
    return 1;
}
int searchbyphone(AddressBook *addressBook,char *phone)// search by phone;
{
    phone:
    printf("Enter the number to search\n");
    scanf(" %[^\n]",phone);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            printf("Contact Found:\n");
            printf("Name=%s,",addressBook->contacts[i].name);
            printf("phone=%s,",addressBook->contacts[i].phone);
            printf("Email=%s,",addressBook->contacts[i].email);
	    printf("ADDRESS=%s,",addressBook->contacts[i].addr);
             printf("\n");
            return 0;
            
        }
    }
     printf("No contact found\n");
     goto phone;
     return 1;
}
int searchbyaddress(AddressBook *addressBook,char *addr)//search by address
{
	
addr:
	printf("enter the address u want to search\n");
	scanf(" %[^\n]",addr);
	for(int i=0;i<addressBook->contactCount;i++)
	{
		if(strcmp(addressBook->contacts[i].addr,addr)==0)
		{
		  printf("Contact Found:\n");
            printf("Name=%s,",addressBook->contacts[i].name);
            printf("phone=%s,",addressBook->contacts[i].phone);
            printf("Email=%s,",addressBook->contacts[i].email);
	    printf("ADDRESS=%s,",addressBook->contacts[i].addr);
             printf("\n");
           return 0;
		}
        }
    

        printf("No address found\n");
        goto addr;
    


    return 1;

}
int searchbyname(AddressBook *addressBook,char *name)// search by name;
{
    int found=0;
    name:
    printf("Enter the name to search\n");
   // getchar();
    scanf(" %[^\n]",name);
   // printf("%d",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        //printf("%s == %s",addressBook->contacts[i].name,name);
        

        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            printf("Contact Found:\n");
            printf("Name=%s,",addressBook->contacts[i].name);
            printf("phone=%s,",addressBook->contacts[i].phone);
            printf("Email=%s,",addressBook->contacts[i].email);
	    printf("ADDRESS=%s,",addressBook->contacts[i].addr);
             printf("\n");
            found=1;
        }
    }
    if(found==0){
        printf("No contact found\n");
        goto name;
    }
  
    
    return 0;
   
}
void searchContact(AddressBook *addressBook) 
{

    /* Define the logic for search */
    char name[20],phone[30],email[20],addr[256];
    int search_opt;
    contact:
    printf("Select your choice :\n 1.name\n2.phone\n3.email\n4.address\n");
    printf("Enter your choice : ");
    scanf("%d",&search_opt);
    switch(search_opt)
    {
        case 1:
        searchbyname(addressBook,name);
        break;
        case 2:
        searchbyphone(addressBook,phone);
        break;
        case 3:
        searchbyemail(addressBook,email);
	break;
	case 4:
	searchbyaddress(addressBook,addr);
        break;
        default:
        printf("Invalid input contact not found\n");
        goto contact;

    }
   
    
}
int edit_email(AddressBook *addressBook,char *email)// edit my mail
{
   
    int found=0;
    char new_email[100];
     edit:
    printf("enter the mail u want to edit\n");
    scanf(" %[^\n]",email);
    for(int i=0;i<=addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            found=1;
            printf("Contact found\n");
            editemail:
            printf("Enter the new mail for update : ");
            scanf(" %[^\n]",new_email);
            if(myemail_valid(addressBook,new_email))
            {
                printf("Contact Updated\n");
                printf("Name=%s,",addressBook->contacts[i].name);
                printf("phone=%s,",addressBook->contacts[i].phone);
                printf("Email=%s,",strcpy(addressBook->contacts[i].email,new_email));
                 printf("\n");
               return 0;
            }
            else
            {
                printf("Invalid name\n");
                goto editemail;
                return 1;

            }
        }
    }
    if(found=1)
    {
        printf("Contact not found\n");
        goto edit;
    }
}
int edit_phone(AddressBook *addressBook,char *phone)//edit by phone;
//Here AddressBook addressBook; is a variable declaration — like creating an object/instance of the structure AddressBook.
{
    
    int found=0;
    char new_phone[100];
    edit:
    printf("enter the phone num u want to edit\n");
    scanf(" %[^\n]",phone);
    for(int i=0;i<=addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            found=1;
            printf("Contact found\n");
            editphone:
            printf("Enter the new phone num for update : ");
            scanf(" %[^\n]",new_phone);
            if(myphone_valid(addressBook,new_phone))
            {
                printf("Contact Updated\n");
                printf("Name=%s,",addressBook->contacts[i].name);
                printf("phone=%s,",strcpy(addressBook->contacts[i].phone,new_phone));
                printf("Email=%s,",addressBook->contacts[i].email);
                 printf("\n");
               return 0;
            }
            else
            {
                printf("Invalid name\n");
                goto editphone;
                return 1;

            }
        }
    }
    if(found=0)
    {
        printf("Contact not found\n");
        goto edit;
    }
}
int edit_name(AddressBook *addressBook,char *name)// edit my name for multi same names;
{
    int found = 0;
    int matches[50]; 
    int matchCount = 0;
    edit:
     printf("Enter the name to edit: ");
    scanf(" %[^\n]", name);
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0) 
        {
            matches[matchCount++] = i;
            found = 1;
        }
    }

    if (!found) {
        printf("No contact found with the name: %s\n", name);
        return 0;
        goto edit;
    }
    printf("Found %d matches for the name '%s':\n", matchCount, name);
    for (int i = 0; i < matchCount; i++) 
    {
        int index = matches[i];
         printf("Name=%s,",addressBook->contacts[index].name);
        printf("phone=%s,",addressBook->contacts[index].phone);
        printf("Email=%s,",addressBook->contacts[index].email);
         printf("\n");

        
    }
    int choice;
    printf("Enter the number of the contact to edit (1 to %d): ", matchCount);
    scanf("%d", &choice);

    if (choice < 1 || choice > matchCount) 
    {
        printf("Invalid choice. Edit canceled.\n");
        return 0;
    }
    int editIndex = matches[choice - 1];
    char new_name[100];

    printf("Enter the new name: ");
    scanf(" %[^\n]", new_name);
    if (myname_valid(addressBook,new_name)) 
    {
        strcpy(addressBook->contacts[editIndex].name, new_name);
        printf("Contact updated successfully.\n");
        printf("Updated Details:\n");
        printf("Name=%s,",addressBook->contacts[editIndex].name);
        printf("phone=%s,",addressBook->contacts[editIndex].phone);
        printf("Email=%s,",addressBook->contacts[editIndex].email);
         printf("\n");


    }
    else 
    {
        printf("Invalid name. Edit canceled.\n");
    }

    return 1;
}
void editContact(AddressBook *addressBook) 
{
       char name[20],phone[30],email[20];
         int edit_choice;
         contact:
         printf("select your choice \n1.name\n2.phone\n3.email\n");
         printf("Enter the choice\n");
         scanf("%d",&edit_choice);
         switch(edit_choice)
         {
            case 1:
            edit_name(addressBook,name);
            break;
            case 2:
            edit_phone(addressBook,phone);
            break;
            case 3:
            edit_email(addressBook,email);
            break;
            default:
            printf("Invalid input\n");
            goto contact;

         }
        
}
int delete_email(AddressBook * addressBook,char *email)// delete by email;
{
    int found=0;
    delete:
    printf("Enter the mail to delete: ");
    scanf(" %[^\n]",email);
     for (int i = 0; i < addressBook->contactCount; i++)
      {
        if (strcmp(addressBook->contacts[i].email, email) == 0) 
        {
            found = 1;
            printf("Contact found and deleted: %s\n", email);
            for (int j = i; j < addressBook->contactCount - 1; j++) 
            {
               
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            break; 
        }
    }

    if (!found) 
    {
        printf("Contact not found: %s\n", email);
        goto delete;
    }

    return found;

}
int delete_phone(AddressBook * addressBook,char *phone)// delete by phone number;
{
    int found=0;
    delete:
    printf("Enter the number to delete: ");
    scanf(" %[^\n]",phone);
     for (int i = 0; i < addressBook->contactCount; i++)
      {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) 
        {
            found = 1;
            printf("Contact found and deleted: %s\n", phone);
            for (int j = i; j < addressBook->contactCount - 1; j++) 
            {
               
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            break; 
        }
    }

    if (!found) 
    {
        printf("Contact not found: %s\n", phone);
        goto delete;
    }

    return found;
}
int delete_name(AddressBook *addressBook,char *name)// delete by 
{
    
    int found = 0;
    int matches[100]; 
    int matchCount = 0;
   // char name;
    delete:

    printf("Enter the name\n");
    scanf(" %[^\n]",name);
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, name) == 0) {
            matches[matchCount++] = i;
            found = 1;
        }
    }

    if (!found)
     {
        printf("No contact found with the name: %s\n", name);
        goto delete;
        return 0;
    }
    printf("Found %d matches for the name '%s':\n", matchCount, name);
    for (int i = 0; i < matchCount; i++) 
    {
        int index = matches[i];
        printf("Name=%s,",addressBook->contacts[index].name);
        printf("phone=%s,",addressBook->contacts[index].phone);
        printf("Email=%s,",addressBook->contacts[index].email);
         printf("\n");

         
             
    }
    int choice;
    printf("Enter the number of the contact to delete (1 to %d): ", matchCount);
    scanf("%d", &choice);

    if (choice < 1 || choice > matchCount) 
    {
        printf("Invalid choice. Deletion canceled.\n");
        return 0;
    }
    int deleteIndex = matches[choice - 1];
    for (int i = deleteIndex; i < addressBook->contactCount - 1; i++) 
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
    return 1;
}




void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
     char name[20],phone[30],email[20];
    int delete_choice;
    //char input[30];
    contact:
    printf("Select your choice for deletion criteria:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &delete_choice);
    if (delete_choice < 1 || delete_choice > 3)
     {
        printf("Invalid choice. Please select a valid option.\n");
        return;
    }
    switch(delete_choice)
    {
        case 1:
            delete_name(addressBook,name);
            break;
            case 2:
            delete_phone(addressBook,phone);
            break;
            case 3:
            delete_email(addressBook,email);
            break;
            default:
            printf("Invalid input\n");
            goto contact;

    }

}
    

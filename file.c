#include <stdio.h>
#include "file.h"

int saveContactsToFile(AddressBook *addressBook) 
{
    FILE *file=fopen("saveall.txt","w");
    if(file==NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }
    printf("THE contact count writing into file %d\n",addressBook->contactCount);
    fprintf(file,"#%d\n",addressBook->contactCount);
    //ftell(file);
    //printf("%ld",ftell(file));
    //printf(file,"#%d\n",addressBook->contactCount);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(file,"%s|%s|%s|%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].addr);
       
    }
    

    fclose(file);
    return 0;
    
  
}

int loadContactsFromFile(AddressBook *addressBook) 
{
    printf("Loading Contacts from file to Structure\n");
   FILE *file=fopen("saveall.txt","r");
    if(file==NULL)
    {
        printf("Error :could not open the file\n");
        return 1;
    }
     fscanf(file,"#%d\n",&(addressBook->contactCount));
     printf("Count from the load function => %d\n",addressBook->contactCount);
    char line[256];
    int i=0;
    while(fgets(line,sizeof(line),file))
    {
	if (line[0] == '\n')   // skip empty line
        continue;
	    


        sscanf(line,"%[^|]|%[^|]|%[^|]|%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].addr);
    i++;
    }
    addressBook->contactCount=i;
    printf("#%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%s,",addressBook->contacts[i].name);
        printf("%s,",addressBook->contacts[i].phone);
        printf("%s",addressBook->contacts[i].email);
        printf("%s\n",addressBook->contacts[i].addr);
    }
    fclose(file);
    return 0;
    
}

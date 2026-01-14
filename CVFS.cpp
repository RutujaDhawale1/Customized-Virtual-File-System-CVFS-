////////////////////////////////////////////////////////////////////////////////
//
//  Header File Inclusion
//
////////////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<stdbool.h>

#include<iostream>

using namespace std;

///////////////////////////////////////////////////////////////////////////////////////
//
//    User Defined Macros
//
///////////////////////////////////////////////////////////////////////////////////////

// Max File Size
#define MAXFILESIZE 100 

// Maximum number of files that we can open
#define MAXOPENEDFILES 20 

// Maximum number of files that we can creat
#define MAXINODE 5

#define READ 1
#define WRITE 2
#define EXWCUTE 4

#define REGULARFILE 1
#define SPECIALFILE 2

#define START 0
#define CURRENT 1
#define END 2

#define EXECUTE_SUCCESS 0

///////////////////////////////////////////////////////////////////////////////////////
//
//    User Defined Macros for error handling
//
///////////////////////////////////////////////////////////////////////////////////////

#define  ERR_INVALID_PARAMETER -1
#define ERR_NO_INODES -2
#define ERR_FILE_ALREADY_EXIST -3
#define ERR_FILE_NOT_EXIST -4
#define ERR_PERMISSION_DENIED -5
#define ERR_INSUFFICIENT_SPACE -6
#define ERR_INSUFFICIENT_DATA -7


///////////////////////////////////////////////////////////////////////////////////////
//
//     Structure Name :     BootBlock
//     Description :        Hold information to Boot the Operating System
//
///////////////////////////////////////////////////////////////////////////////////////

struct BootBlock
{
    char Information[100];
};

///////////////////////////////////////////////////////////////////////////////////////
//
//     Structure Name :     SuperBlock
//     Description :        Hold information about the File System
//
///////////////////////////////////////////////////////////////////////////////////////

struct SuperBlock
{
    int TotalInodes;
    int FreeInodes;
};

///////////////////////////////////////////////////////////////////////////////////////
//
//     Structure Name :     Inode
//     Description :        Hold information about the File
//
///////////////////////////////////////////////////////////////////////////////////////

typedef struct Inode
{
    char FileName[50];
    int InodeNumber;
    int FileSize;
    int ActualFileSize;
    int FileType;
    int ReferenceCount;
    int LinkCount;
    int Permission;
    char *Buffer;

    struct Inode *next;
}INODE, *PINODE, **PPINODE;

///////////////////////////////////////////////////////////////////////////////////////
//
//     Structure Name :     FileTable
//     Description :        Hold information about the  opened File
//
///////////////////////////////////////////////////////////////////////////////////////

typedef struct FileTable
{
    int ReadOffset;
    int WriteOffset;
    int Count;
    int Mode;
    PINODE ptrinode;
}FILETABLE, *PFILETABLE;

///////////////////////////////////////////////////////////////////////////////////////
//
//     Structure Name :     UAREA
//     Description :        Hold information about the Process
//
///////////////////////////////////////////////////////////////////////////////////////

struct UAREA
{
    char ProcessName[50];
    PFILETABLE UFDT[MAXOPENEDFILES];
};


///////////////////////////////////////////////////////////////////////////////////////
//
//     Global Variables or Objects used int the Project
//
///////////////////////////////////////////////////////////////////////////////////////

BootBlock bootobj;
SuperBlock superobj;
PINODE head = NULL;
UAREA uareaobj;

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     InitialiseUAREA
//     Description :       it is used to initialise the contents of UAREA
//     Author :            Rutuja Suresh Dhawale 
//     Date :              10/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

void InitialiseUAREA()
{
    strcpy(uareaobj.ProcessName, "Myexe");

    int i = 0;

    while(i < MAXOPENEDFILES)
    {
        uareaobj.UFDT[i] = NULL;
        i++;
    }
    cout<<"Marvellous CVFS : UAREA initialised Successfully\n";
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     InitialiseSuperBlock
//     Description :       it is used to initialise the contents of Super block
//     Author :            Rutuja Suresh Dhawale 
//     Date :              10/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////


void InitialiseSuperBlock()
{
    superobj.TotalInodes = MAXINODE;
    superobj.FreeInodes = MAXINODE;

    cout<<"Marvellous CVFS : SuperBlock initialised Successfully\n";
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     CreateDILB
//     Description :       it is used to create the LinkedList of Inodes
//     Author :            Rutuja Suresh Dhawale 
//     Date :              10/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

void CreateDILB()
{
    int i = 1;
    PINODE newn = NULL;
    PINODE temp = head;

    while(i <= MAXINODE)
    {
        newn = new INODE;

        newn -> InodeNumber = i;
        newn -> FileSize = 0;
        newn -> ActualFileSize = 0;
        newn -> LinkCount = 0;
        newn -> Permission = 0;
        newn -> FileType = 0;
        newn -> ReferenceCount = 0;
        newn -> Buffer = NULL;
        newn -> next = NULL;

        if(temp == NULL)
        {
            head = newn;
            temp = head;

        }
        else
        {
            temp -> next = newn;
            temp = temp -> next;

        }

        i++;
    }

    cout<<"Marvellous CVFS : DILB created Successfully\n";
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     StartAuxilaryDataInitialisation
//     Description :       it is used to initialise the Auxilary Data
//     Author :            Rutuja Suresh Dhawale 
//     Date :              10/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

void StartAuxilaryDataInitialisation()
{
    strcpy(bootobj.Information , "Boot Process of Operating System Done");

    cout<<bootobj.Information<<"\n";

    InitialiseSuperBlock();

    CreateDILB();

    InitialiseUAREA();

    cout<<"Marvellous CVFS : Auxilary Data Initialise Successfully\n";
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     DisplayHelp
//     Description :       it is used to Display information about the Command
//     Author :            Rutuja Suresh Dhawale 
//     Date :              11/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

void DisplayHelp()
{
    printf("-------------------------------------------------------------------\n");
    printf("-----------------Command Manual of Marvellous CVFS ----------------\n");
    printf("-------------------------------------------------------------------\n");

    printf("man: it is used to display  specific maual page of Command\n");
    printf("exit : It is used to terminate the Shell of Marvellous CVFS\n");
    printf("clear: it is used to clear the console of Marvellous CVFS\n");
    printf("creat: it is used to create new regular file\n");
    printf("unlink: it is used to delete existing file\n");
    printf("stat : It is used to display statistical information about file\n");
    printf("ls : It is used to list out all files from the directory\n");
    printf("write: It is used to write the data into the file\n");
    printf("Read : it is used to read the dat afrom the file\n");


    // Add more Options here

    printf("-------------------------------------------------------------------\n");

}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     ManPage
//     Description :       it is used to Display Manual Page of the Command
//     Input :             It Accepts the Command Name
//     Output :            Displays the manual details of the commands
//     Author :            Rutuja Suresh Dhawale 
//     Date :              11/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

void ManPage(
                char *name      // name of command
            )
{
    if(strcmp(name, "creat") == 0)
    {
        printf("Description : This command is used to creat new regular file on our file system\n");

        printf("Usage : creat File_name Permissions\n");
        printf("File_name : the name of file that you want to create\n");
        printf("Permissions : \n1 : read, \n2 : write, \n3 : read + write\n");
    }
    else if(strcmp(name,"exit") == 0)
    {
        printf("Description : This command is used to terminate the Marvellous CVFS\n");

        printf("Usage : exit\n");
       
    }  
    else if(strcmp(name,"unlink") == 0)
    {
        printf("Description : This command is used to delete regular file from file system\n");

        printf("Usage : unlink File_name\n");
        printf("File_name : the name of file that you want to delete\n");
       
    }
    else if(strcmp(name,"stat") == 0)
    {
        printf("Description : This command is used to display statistical information about the file\n");

        printf("Usage : stat File_name\n");
        printf("File_name : the name of file whose information you want to display\n");
    }

    else if(strcmp(name,",ls") == 0)
    {
        printf("Description : This command is used to list all files names from directory\n");

        printf("Usage : ls\n");
       
    }
    else if(strcmp(name,",write") == 0)
    {
        printf("Description : This command is used to write the data into the file\n");

        printf("Usage : write File_Descriptor\n");
        printf("File_Descriptor : Its a value returned by creat system call\n");
       
    }
    else if(strcmp(name,",read") == 0)
    {
        printf("Description : This command is used to read the data from the file\n");

        printf("Usage : read File_Descriptor Size\n");

        printf("File_Descriptor : its a value returned by create the system call\n");
        printf("Size : number of bytes that you want to read from the file\n");
       
    }

    // Add more Options here
    else
    {
        printf("No manual entry for %s\n", name);
    }
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     IsFileExists
//     Description :       it is used to check whether the given file name is exist or not
//     Input :             It Accepts the file name 
//     Output :            it returns boolean value (True : if present False: if not present)
//     Author :            Rutuja Suresh Dhawale 
//     Date :              11/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

bool IsFileExists(
                    char *name      // Name of file that we want to check
                )
{
       PINODE temp = head;
       bool bFlag = false;
       
       while(temp != NULL)
       {
            if((strcmp(name, temp -> FileName) == 0) && (temp -> FileType == REGULARFILE))
            {
                bFlag = true;
                break;
            }

            temp = temp -> next;
       }

       return bFlag;
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     CreateFile
//     Description :       it is used to create a new regular file
//     Input :             It Accepts the file name and permission
//     Output :            it returns the file descriptor
//     Author :            Rutuja Suresh Dhawale 
//     Date :              11/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

int CreateFile(
                char *name,         // Name of File
                int permission       // Permission to create file
            )    
{

    PINODE temp = head;
    int i = 0;

    printf("Current Inodes Remaning : %d\n",superobj.FreeInodes);

    // Filters

    // If file name is missing
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }

    // If entered permission is invalid
    if(permission < 1 || permission > 3)
    {
        return ERR_INVALID_PARAMETER;
    }

    // Check whether empty inode is there or not
    if(superobj.FreeInodes == 0)
    {
        return ERR_NO_INODES;
    }

    // Check whether file is already exist or not
    if(IsFileExists(name) == true)
    {
        return ERR_FILE_ALREADY_EXIST;
    }

    // Loop to search FreeInode
    while(temp != NULL)
    {
        if(temp -> FileType == 0)
        {
            break;
        }
        temp = temp -> next;
    }    

    // Inode not found
    if(temp == NULL)
    {
        printf("Inode not found\n");
        return ERR_NO_INODES;
    }

    // search first non NULL value from UFDT
    for(i= 0; i < MAXINODE; i++)
    {
        if(uareaobj.UFDT[i] == NULL)
        {
            break;
        }
    }

    if(i == MAXINODE)
    {
        printf("Unable to create file as MAX OPENED FILE LIMIT REACHED\n");
        return -1;
    }

    // Allocate memory for file table
    uareaobj.UFDT[i] = (PFILETABLE)malloc(sizeof(FILETABLE));

    // Initialize elements of file table
    uareaobj.UFDT[i] -> ReadOffset = 0;
    uareaobj.UFDT[i] -> WriteOffset = 0;
    uareaobj.UFDT[i] -> Count = 1;
    uareaobj.UFDT[i] -> Mode = permission;
   
    // Connect fike table with IIT
    uareaobj.UFDT[i] -> ptrinode = temp;

    strcpy(uareaobj.UFDT[i] -> ptrinode -> FileName, name);

    uareaobj.UFDT[i] -> ptrinode -> FileSize = MAXFILESIZE;
    uareaobj.UFDT[i] -> ptrinode -> ActualFileSize = 0;
    uareaobj.UFDT[i] -> ptrinode -> FileType = REGULARFILE;
    uareaobj.UFDT[i] -> ptrinode -> ReferenceCount = 1;
    uareaobj.UFDT[i] -> ptrinode -> LinkCount = 1;
    uareaobj.UFDT[i] -> ptrinode -> Permission = permission;

    //Allocate memory for Buffer

    uareaobj.UFDT[i] -> ptrinode -> Buffer = (char *)malloc(MAXFILESIZE);

    // Decrement the number of free inodes by 1 because one created 
    superobj.FreeInodes--;
    return i;

}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     UnlinkFile
//     Description :       it is used to delete a regular file
//     Input :             It Accepts the file name 
//     Output :            it returns nothing
//     Author :            Rutuja Suresh Dhawale 
//     Date :              15/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

// Marvellous CVFS > unlink Demo.txt
int UnlinkFile(
                    char *name         // Name of file
                )
{
    int i = 0;

    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(IsFileExists(name) == false)
    {
        return ERR_FILE_NOT_EXIST;
    }

    for(i = 0; i < MAXINODE; i++)
    {
        if(uareaobj.UFDT[i] != NULL)
        {
            if(strcmp(uareaobj.UFDT[i] -> ptrinode -> FileName, name) == 0)
            {
                // Deallocate the memory of Buffer 
                free(uareaobj.UFDT[i] -> ptrinode -> Buffer);

                // Reset all Values of Inode
                uareaobj.UFDT[i] -> ptrinode -> FileSize = 0;
                uareaobj.UFDT[i] -> ptrinode -> ActualFileSize = 0;
                uareaobj.UFDT[i] -> ptrinode -> LinkCount = 0;
                uareaobj.UFDT[i] -> ptrinode -> Permission = 0;
                uareaobj.UFDT[i] -> ptrinode -> FileType = 0;
                uareaobj.UFDT[i] -> ptrinode -> ReferenceCount = 0;

                // Deallocate memory of File table
                free(uareaobj.UFDT[i]);

                // Set NULL to UFDT Member
                uareaobj.UFDT[i] = NULL;

                // Increment the value of Free Inodes Count
                superobj.FreeInodes++;

                break;
            }   // End of if
        }    // End of if
    }      // End of For

    return  EXECUTE_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     ls_File
//     Description :       it is used to display the information about all files in the directory 
//     Input :             It accepts nothing
//     Output :            It returns nothing
//     Author :            Rutuja Suresh Dhawale 
//     Date :              15/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

// Marvellous CVFS > ls

void ls_File()
{
    PINODE temp = head;

    while(temp != NULL)
    {
        if(temp -> FileType != 0)
        {
            printf("%s\n", temp -> FileName);
        }

        temp = temp -> next;
    }
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     stat_File
//     Description :       it is used to display the information about the given files
//     Input :             it accepts file name
//     Output :            it returns nothing
//     Author :            Rutuja Suresh Dhawale 
//     Date :              15/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

// Marvellous CVFS > stat Demo.txt

int stat_file(
                    char *name         // Name of file
              )
{
    
    PINODE temp = head;
    int i = 0;

    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(IsFileExists(name) == false)
    {
        return ERR_FILE_NOT_EXIST;
    }

    while(temp != NULL)
    {
        if((strcmp(name, temp -> FileName) == 0) && (temp -> FileType != 0))
        {
            printf("------------Statistical Information Of File-------------\n");

            printf("File name : %s\n", temp -> FileName);
            printf("File size on Disk : %d\n", temp -> FileSize);
            printf("Actual File Size : %d\n", temp -> ActualFileSize);
            printf("Link count : %d\n", temp -> LinkCount);
            printf("File permission:");

            if(temp -> Permission == READ)
            {
                printf("Read\n");
            }
            else if(temp -> Permission == WRITE)
            {
                printf("Write\n");
            }
            else if(temp -> Permission == READ + WRITE)
            {
                printf("Read + Write\n");
            }
            printf("File type : ");
            if(temp -> FileType == REGULARFILE)
            {
                printf("Regular File\n");
            }
            else if(temp -> FileType == SPECIALFILE)
            {
                printf("Special File\n");
            }
            printf("--------------------------------------------------------\n");
        }

        temp = temp -> next;
    }
    

    return  EXECUTE_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     write_File
//     Description :       it is used to write the content into the file
//     Input :             file Descriptor
//                         Address Of Buffer which contains data
//                         Size of data that we want to write 
//     Output :            Numberof Bytes successfully written into the file
//     Author :            Rutuja Suresh Dhawale 
//     Date :              15/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

// Marvellous CVFS > write 3

int write_file(
                    int fd,         // File Descriptor of file
                    char *data,     // Data that we want to write
                    int size        // Size of data that we want to rite
              )
{
    unsigned long int offset = 0;

    printf("File Descriptor is: %d\n", fd);
    printf("data that we want to write : %s\n", data);
    printf("Number of bytes that we want to write : %d\n",size);

    // Invalid Value of fd
    if(fd < 0 || fd > MAXOPENEDFILES)
    {
        return ERR_INVALID_PARAMETER;
    }

    // File is opened or created with the given fd
    if(uareaobj.UFDT[fd] == NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }

    // IF there is no permission to write the data into the file
    if(uareaobj.UFDT[fd] -> ptrinode -> Permission < WRITE)
    {
        return ERR_PERMISSION_DENIED;
    }
    // unable to write as there is no  sufficient space
    if((MAXFILESIZE - uareaobj.UFDT[fd] -> WriteOffset) < size)
    {
        return ERR_INSUFFICIENT_SPACE;
    }

    // write the actual data
    strncpy(uareaobj.UFDT[fd] -> ptrinode -> Buffer + uareaobj.UFDT[fd] -> WriteOffset, data,size);

    // update the write offset
    uareaobj.UFDT[fd] -> WriteOffset = uareaobj.UFDT[fd] -> WriteOffset + size;

    // Update the actual size of file after writting the new data
    uareaobj.UFDT[fd] -> ptrinode -> ActualFileSize = uareaobj.UFDT[fd] -> ptrinode -> ActualFileSize + size;
    return size;
}

///////////////////////////////////////////////////////////////////////////////////////
//
//     Function Name :     read_File
//     Description :       it is used to read the content from the file
//     Input :             file Descriptor
//                         Address Of Buffer
//                         Size of data that we want to read 
//     Output :            Numberof Bytes successfully read from the file
//     Author :            Rutuja Suresh Dhawale 
//     Date :              15/08/2025      
//
///////////////////////////////////////////////////////////////////////////////////////

// Marvellous CVFS > read 3(fd) 10(size)

int read_file(
                int fd,         // File descriptor
                char *data,     // Address of empty buffer
                int size        // Number of bytes that we want to read
              )
{
    // Invalid Value of fd
    if(fd < 0 || fd > MAXOPENEDFILES)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(data == NULL || size <= 0)
    {
        return ERR_INVALID_PARAMETER;
    }

    // File is opened or created with the given fd
    if(uareaobj.UFDT[fd] == NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }

    // IF there is no permission to write the data into the file
    if(uareaobj.UFDT[fd] -> ptrinode -> Permission < READ)
    {
        return ERR_PERMISSION_DENIED;
    }  

    // unable to read as there is no  sufficient space
    if((MAXFILESIZE - uareaobj.UFDT[fd] -> ReadOffset) < size)
    {
        return ERR_INSUFFICIENT_DATA;
    }

    strncpy(data, uareaobj.UFDT[fd] -> ptrinode -> Buffer + uareaobj.UFDT[fd] -> ReadOffset, size);

    uareaobj.UFDT[fd] -> ReadOffset = uareaobj.UFDT[fd] -> ReadOffset + size;

    return size;

}


///////////////////////////////////////////////////////////////////////////////////////
//
//      Entry Point Function of  Project (main)
//
//////////////////////////////////////////////////////////////////////////////////////


int main()
{
    char str[80] = {'\0'};
    int iCount = 0;
    int iRet = 0;
    char Command[5][80];
    // tokenization of commands
    char InputBuffer[MAXFILESIZE] = {'\0'};
    // to write the data
    char *EmptyBuffer = NULL;
    // to read data from file take empty tin

    StartAuxilaryDataInitialisation();

    cout<<"-------------------------------------------------------------------\n";
    cout<<"---------------Marvellous CVFS Started Successfully----------------\n";
    cout<<"-------------------------------------------------------------------\n";

    while(1)
    {
        fflush(stdin);

        strcpy(str,"");

        printf("\n Marvellous CVFS >");
        fgets(str, sizeof(str), stdin);

        iCount = sscanf(str, "%s %s %s %s",Command[0],Command[1],Command[2],Command[3]);

        fflush(stdin);

       // printf("Value of iCount is : %d\n",iCount);

        if(iCount == 1)
        {
            // Marvellous CVFS > exit
            if(strcmp(Command[0], "exit") == 0)
            {
                printf("Thank you for using Marvellous CVFS\n");
                printf("Deallocating all resources...\n");

                break;
            }
            // Marvellous CVFS > help

            else if(strcmp(Command[0],"help") == 0)
            {
                DisplayHelp();
            }
            // Marvellous CVFS > cls

            else if(strcmp(Command[0], "cls") == 0)
            {
                system("cls");
            }

            // Marvellous CVFS > ls
            else if(strcmp(Command[0], "ls") == 0)
            {
                ls_File();
            }

            else
            {
                printf("Command not Found...\n");
                printf("Please Refer Help option or use man Command\n");
            }   // End of invalid Command Part

        }   // End of if iCount == 1

        else if(iCount == 2)
        {
            //Marvellous CVFS > man creat
            if(strcmp(Command[0], "man") == 0)
            {
                ManPage(Command[1]);
            }
            // Marvellous CVFS > unlink Demo.txt

            else if(strcmp(Command[0], "unlink") == 0)
            {
                iRet = UnlinkFile(Command[1]);

                if(iRet ==  EXECUTE_SUCCESS)
                {
                    printf("Unlink Operation is Successfully performed\n");
                }

                else if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error : Unable to do Unlink Activity as File is not present\n");
                }

                else if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameters for the function\n");
                    printf("please check Man Page for more details\n");
                }
            }

            // Marvellous CVFS > write 3

            else if(strcmp(Command[0],"write") == 0)
            {
                printf("Please Enter the data that you want to write into the file : \n");
                scanf("%[^'\n]s",InputBuffer);

                fflush(stdin);

                iRet = write_file(atoi(Command[1]), InputBuffer, strlen(InputBuffer) -1);

                if(iRet == ERR_INSUFFICIENT_SPACE)
                {
                    printf("Error : Insufficient space in the data block for the file\n");
                }

                else if(iRet == ERR_PERMISSION_DENIED)
                {
                    printf("Error : Unable to write as there is no writ epermission\n");
                }
                else if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameters for the function\n");
                    printf("Please check manpage for more details\n ");
                    
                }
                else if(ERR_FILE_NOT_EXIST)
                {
                    printf("Error : FD is invalid\n ");
                }
                else 
                {
                    printf("%d bytres gets successfully written into the file \n", iRet);
                    printf("data from file is : %s\n", uareaobj.UFDT[0] -> ptrinode -> Buffer);
                }
            }

            else
            {
                printf("Command not Found...\n");
                printf("Please Refer Help option or use man Command\n");
            }   // End of invalid Command Part

        }   // End of if iCount == 2

        else if(iCount == 3)
        {
            //Marvellous CVFS> creat Ganesh.txt 3

            if(strcmp(Command[0],"creat") == 0)
            {
                iRet = CreateFile(Command[1], atoi(Command[2]));

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameters for the function\n");
                    printf("please check Man Page for more details\n");
                }
                else if(iRet == ERR_NO_INODES)
                {
                    printf("Error : unable to create file as there is no Inodes\n");
                }
                else if(iRet == ERR_FILE_ALREADY_EXIST)
                {
                    printf("Error : Unable to create file as file is already existing\n");
                }
                else
                {
                    printf("File is Successfully created with FD : %d\n", iRet);
                }

            }

            // Marvellous CVFS > stat Demo.txt

            else if(strcmp(Command[0], "stat") == 0)
            {
                iRet = stat_file(Command[1]);
                
                if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error : Unable to display Statistics as File is not present\n");
                }
                else if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameters for the function\n");
                    printf("please check Man Page for more details\n");
                }
            }

            // Marvellous CVFS > read 3(fd) 10(size)

            else if(strcmp(Command[0], "read") == 0)
            {
                EmptyBuffer = (char *)malloc(sizeof(atoi(Command[2])));

                iRet = read_file(atoi(Command[1]), EmptyBuffer, atoi(Command[2]));

                if(iRet == ERR_INSUFFICIENT_DATA)
                {
                    printf("Error : Insufficient data in the data block for the file\n");
                }

                else if(iRet == ERR_PERMISSION_DENIED)
                {
                    printf("Error : Unable to read as there is no write permission\n");
                }
                else if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameters for the function\n");
                    printf("Please check manpage for more details\n ");
                    
                }
                else if(iRet = ERR_FILE_NOT_EXIST)
                {
                    printf("Error : FD is invalid\n ");
                }
                else
                {
                    printf("Read operation is successfull\n");
                    printf("Data from file is : %s\n", EmptyBuffer);

                    free(EmptyBuffer);
                }

            }
            else
            {
                printf("Command not Found...\n");
                printf("Please Refer Help option or use man Command\n");
            }   // End of invalid Command Part

        }   // End of if iCount == 3
        else if(iCount == 4)
        {

        }   // End of if iCount == 4
        else
        {
            printf("Command not Found...\n");
            printf("Please Refer Help option or use man Command\n");
        }   // End of invalid Command Part

    }   // End Of while(Custom Shell)


    return 0;

    // End of Main
}
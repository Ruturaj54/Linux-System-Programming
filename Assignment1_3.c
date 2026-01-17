// 3) Check File Access Permission
// • Accept file name and mode (read/write/execute).
// • Use access() to check permission for current process.
// • Print “Accessible / Not accessible” with reason.

#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<errno.h>




void MakeLowercase(char *Mode)
{
    int i = 0;
    char temp = '\0';

    for(i = 0;i < sizeof(Mode);i++)
    {
        if(Mode[i] > 'A' && Mode[i] < 'Z')
        {
            temp = Mode[i];
            temp = temp + 32;
            Mode[i] = temp;
        }
        if(Mode[i] == '\0')
        {
            break;
        }
    }
}

int main()
{
    char FileName[50] = {'\0'};
    char Mode[10] = {'\0'};
    int iRet = 0;
    int accessflag = 0;

    printf("Enter file name : \n");
    scanf("%s",FileName);
    printf("Enter mode to check (read/write/execute) : \n");
    scanf("%s",Mode);

    MakeLowercase(Mode);


    if(access(FileName,F_OK) == -1)
    {
        printf("File does not exist...\n");
        return -1;
    }
    else
    {
        if(strcmp("read",Mode)== 0)
        {
            accessflag = R_OK;
        }
        else if(strcmp("write",Mode)== 0)
        {
            accessflag = W_OK;
        }
        else if(strcmp("execute",Mode)== 0)
        {
            accessflag = X_OK;
        }
        else
        {
            printf("Please enter valid mode\n");
            return -1;
        }
    }

    iRet = access(FileName,accessflag);

    if(iRet != -1)
    {
        printf("File : %s is accessible with Mode : %s\n",FileName,Mode);
    }
    else
    {
        printf("File : %s is NOT ACCESSIBLE with Mode : %s\n",FileName,Mode);   
        printf("Reason : %s\n",strerror(errno));
    }


    return 0;
}


//OUTPUT : 
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// Assignment1_2.c
// Enter mode to check (read/write/execute) : 
// read
// File : Assignment1_2.c is accessible with Mode : read
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// Assignment1_2.c
// Enter mode to check (read/write/execute) : 
// execute
// File : Assignment1_2.c is NOT ACCESSIBLE with Mode : execute
// Reason : Permission denied
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// NoAccess.txt
// Enter mode to check (read/write/execute) : 
// write
// File : NoAccess.txt is NOT ACCESSIBLE with Mode : write
// Reason : Permission denied
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// NoAccess1.txt
// Enter mode to check (read/write/execute) : 
// write
// File : NoAccess1.txt is NOT ACCESSIBLE with Mode : write
// Reason : Permission denied

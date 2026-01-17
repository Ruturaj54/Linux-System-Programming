// 4) Display Complete File Information
// Accept name and display metadata using stat():
// Size, inode, permissions, hard links, owner uid/gid, le type, last access/modify time.

#include<stdio.h>
#include<sys/stat.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include<time.h>


int main()
{
    char FileName[50] = {'\0'};
    struct stat sobj;
    int iRet = 0;

    printf("Enter file name : \n");
    scanf("%s",FileName);

    if(access(FileName,F_OK) == -1)
    {
        printf("File does not exist...\n");
        return -1;
    }

    

    iRet = stat(FileName,&sobj);

    if(iRet == 0)
    {
        printf("Stat works successfully ...\n");

    }
    else
    {
        printf("There is issue in stat..\n");
        return -1;
    }

    printf("INODE Number : %lu\n",sobj.st_ino);
    printf("User ID : %u\n",sobj.st_uid);
    printf("Group ID : %u\n",sobj.st_gid);
    printf("Permissions : %o\n",sobj.st_mode);
    printf("HardLink Number : %lu\n",sobj.st_nlink);
    printf("File Size : %ld bytes\n",sobj.st_size);
    printf("Last Access Time : %s",ctime(&sobj.st_atime));
    printf("Last Modify Time : %s",ctime(&sobj.st_mtime));
    printf("File type is : %d\n",sobj.st_mode);

    return 0;

}

//OUTPUT : 
// uturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// Assignment1_2.c
// Stat works successfully ...
// INODE Number : 2118709
// User ID : 1000
// Group ID : 1000
// Permissions : 100664
// HardLink Number : 1
// File Size : 1733 bytes
// Last Access Time : Sun Jan 18 00:14:15 2026
// Last Modify Time : Thu Jan  8 00:27:05 2026
// File type is : 33204
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// Nofile.txt
// File does not exist...

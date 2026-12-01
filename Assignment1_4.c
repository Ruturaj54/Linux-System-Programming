// 4) Display Complete File Information
// Accept name and display metadata using stat():
// Size, inode, permissions, hard links, owner uid/gid, le type, last access/modify time.

#include<stdio.h>
#include<sys/stat.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include<time.h>


// st_mode holds both the type and the permission bits; the S_IS* macros decode the type
const char *FileType(mode_t mode)
{
    if(S_ISREG(mode))  return "Regular file";
    if(S_ISDIR(mode))  return "Directory";
    if(S_ISLNK(mode))  return "Symbolic link";
    if(S_ISCHR(mode))  return "Character device";
    if(S_ISBLK(mode))  return "Block device";
    if(S_ISFIFO(mode)) return "FIFO (named pipe)";
    if(S_ISSOCK(mode)) return "Socket";
    return "Unknown";
}

int main()
{
    char FileName[50] = {'\0'};
    struct stat sobj;
    int iRet = 0;

    printf("Enter file name : \n");
    if(scanf("%49s",FileName) != 1)
    {
        return -1;
    }

    if(access(FileName,F_OK) == -1)
    {
        printf("File does not exist...\n");
        return -1;
    }

    

    iRet = lstat(FileName,&sobj);      // lstat so a symbolic link reports itself, not its target

    if(iRet == 0)
    {
        printf("Stat works successfully ...\n");

    }
    else
    {
        printf("There is issue in stat..\n");
        return -1;
    }

    printf("INODE Number : %lu\n",(unsigned long)sobj.st_ino);
    printf("User ID : %u\n",(unsigned int)sobj.st_uid);
    printf("Group ID : %u\n",(unsigned int)sobj.st_gid);
    printf("Permissions : %o\n",(unsigned int)(sobj.st_mode & 0777));
    printf("HardLink Number : %lu\n",(unsigned long)sobj.st_nlink);
    printf("File Size : %lld bytes\n",(long long)sobj.st_size);
    printf("Last Access Time : %s",ctime(&sobj.st_atime));
    printf("Last Modify Time : %s",ctime(&sobj.st_mtime));
    printf("File type is : %s\n",FileType(sobj.st_mode));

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
// Permissions : 664
// HardLink Number : 1
// File Size : 1733 bytes
// Last Access Time : Sun Jan 18 00:14:15 2026
// Last Modify Time : Thu Jan  8 00:27:05 2026
// File type is : Regular file
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file name : 
// Nofile.txt
// File does not exist...

// 1) Open File
// • Accept file name from user and open it using open().
// • Print: success message + returned file descriptor.
// • Handle errors using perror().

#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<string.h>

int main()
{

    int fd = 0;
    char Arr[50] = {'\0'};

    printf("Enter File Name to open : \n");
    if(scanf("%49s",Arr) != 1)
    {
        return -1;
    }

    fd = open(Arr,O_RDONLY);

    if(fd == -1)
    {
        printf("Error: Issue while opening file\n");
        printf("Error : %s\n",strerror(errno));
        return -1;
    }
    
    printf("File : %s Opened Successfully with FD : %d\n",Arr,fd);
    close(fd);
    return 0;
}


/*
OUTPUT : 
ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ gcc Assignment1_1.c -o Myexe
ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
Enter File Name to open : 
Demo.txt
File : Demo.txt Opened Successfully with FD : 3

ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
Enter File Name to open : 
NOfile.txt
Error: Issue while opening file
Error : No such file or directory

*/
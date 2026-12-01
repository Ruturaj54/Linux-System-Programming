// 2) Open File in Given Mode
// • Accept file name and mode (R, W, RW, A) from user.
// • Convert mode to flags (O_RDONLY, O_WRONLY, O_RDWR, O_WRONLY | O_APPEND | O_CREAT).
// • Open file accordingly and display fd.

#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<string.h>

int main()
{
    int fd = 0;
    char Arr[50] = {'\0'};
    char Mode[3] = {'\0'};

    printf("Enter file Name to be opened :\n");
    if(scanf("%49s",Arr) != 1)
    {
        return -1;
    }

    printf("Enter Mode for file to be opened : \n");
    if(scanf("%2s",Mode) != 1)
    {
        return -1;
    }

    if(Mode[0] == 'R' && Mode[1] == '\0')
    {
        fd = open(Arr,O_RDONLY);
    }
    else if(Mode[0] == 'W' && Mode[1] == '\0')
    {
        fd = open(Arr,O_WRONLY);
    }
    else if((Mode[0] == 'R') && (Mode[1] == 'W') && (Mode[2] == '\0'))
    {
        fd = open(Arr,O_RDWR);
    }
    else if(Mode[0] == 'A' && Mode[1] == '\0')
    {
        fd = open(Arr,O_WRONLY | O_APPEND | O_CREAT,0666);
    }
    else
    {
        printf("Select correct Mode\n");
        return -1;
    }

    if(fd == -1)
    {
        printf("Issue while opening file \n");
        printf("Error : %s\n",strerror(errno));
        return -1;
    }

    printf("File : %s Opened Successfully with FD : %d and mode %s\n",Arr,fd,Mode);
    close(fd);

    return 0;
}


/*
OUTPUT : 
gcc Assignment1_2.c -o Myexe
ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe
Enter file Name to be opened :
Demo.txt
Enter Mode for file to be opened : 
RW
File : Demo.txt Opened Successfully with FD : 3 and mode RW
ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe
Enter file Name to be opened :
Hello
Enter Mode for file to be opened : 
R
Issue while opening file 
Error : No such file or directory

*/
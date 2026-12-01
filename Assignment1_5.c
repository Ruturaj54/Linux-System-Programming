// 5) Read N Bytes From File
// •Accept file name and number of bytes N.
// •Read exactly N bytes using read() and print on console.
// •If file contains less than N, print only available bytes

#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<string.h>
#include<stdlib.h>  

int main()
{
    int fd = 0;
    char Arr[50] = {'\0'};
    int iRet = 0;
    int iNo = 0;
    char *Buffer = NULL;

    printf("Enter file Name to be opened :\n");
    if(scanf("%49s",Arr) != 1)
    {
        return -1;
    }

    printf("Enter number of bytes to read from file : \n");
    if((scanf("%d",&iNo) != 1) || (iNo <= 0))
    {
        printf("Number of bytes must be a positive integer\n");
        return -1;
    }

    fd = open(Arr,O_RDONLY);
    if(fd == -1)
    {
        printf("Issue while opening file \n");
        printf("Error : %s\n",strerror(errno));
        return -1;
    }

    Buffer = (char *)malloc(iNo + 1);     // one extra byte for the terminating '\0'
    if(Buffer == NULL)
    {
        printf("Unable to allocate memory\n");
        close(fd);
        return -1;
    }

    iRet = read(fd,Buffer,iNo);
    if(iRet == -1)
    {
        printf("Issue while reading file \n");
        printf("Error : %s\n",strerror(errno));
        free(Buffer);
        close(fd);
        return -1;
    }

    Buffer[iRet] = '\0';                  // read() does not terminate the data
    printf("Number of bytes read : %d\n",iRet);
    printf("Data from file is : %s\n",Buffer);

    free(Buffer);
    close(fd);
    return 0;
}


//OUTPUT : 

// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ touch Marvellous.txt
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ vi Marvellous.txt 
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ cat Marvellous.txt 
// JAY GANESH

// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ gcc Assignment1_5.c -o Myexe
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file Name to be opened :
// Marvellous.txt
// Enter number of bytes to read from file : 
// 3
// Number of bytes read : 3
// Data from file is : JAY

// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file Name to be opened :
// Marvellous.txt
// Enter number of bytes to read from file : 
// 150
// Number of bytes read : 11
// Data from file is : JAY GANESH

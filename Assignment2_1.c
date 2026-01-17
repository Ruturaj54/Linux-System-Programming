// 1) Read Whole File
// •Accept le name and print full content on console.
// •Use a buffer loop (read() until 0).
// •Show total bytes read.

#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>   
#include<string.h>

int main()
{
    int fd = 0;
    char Arr[50] = {'\0'};
    int iRet = 0;
    char Buffer[1];

    printf("Enter file Name to be opened :\n");
    scanf("%s",Arr);

    fd = open(Arr,O_RDONLY);
    if(fd == -1)
    {
        printf("Issue while opening file \n");
        printf("Error : %s\n",strerror(errno));
        return -1;
    }



    printf("Data from file is : \n");

    // iRet = read(fd,Buffer,sizeof(Buffer));

    while((iRet = read(fd,Buffer,sizeof(Buffer))) != 0)
    {
        if(iRet == -1)
        {
            break;
        }
        write(1,Buffer,iRet);
        
    }

    if(iRet == -1)
    {
        printf("Issue while reading file \n");
        printf("Error : %s\n",strerror(errno));
        close(fd);
        return -1;
    }
    

    close(fd);
    return 0;
}


//OUTPUT :
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file Name to be opened :
// Marvellous.txt
// Data from file is : 
// JAY GANESH
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ gcc Assignment2_1.c -o Myexe
// ruturaj@ruturaj-Inspiron-16-5620:~/Desktop/LSP_Assignment$ ./Myexe 
// Enter file Name to be opened :
// Marvellous.txt
// Data from file is : 
// JAY GANESH

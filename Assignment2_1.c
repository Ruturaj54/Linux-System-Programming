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
    char Buffer[1024];     // one read() call per 1 KB instead of per byte
    long long iTotal = 0;

    printf("Enter file Name to be opened :\n");
    if(scanf("%49s",Arr) != 1)
    {
        return -1;
    }

    fd = open(Arr,O_RDONLY);
    if(fd == -1)
    {
        printf("Issue while opening file \n");
        printf("Error : %s\n",strerror(errno));
        return -1;
    }



    printf("Data from file is : \n");
    fflush(stdout);        // printf is buffered and write() is not: flush first so the output stays in order

    // iRet = read(fd,Buffer,sizeof(Buffer));

    while((iRet = read(fd,Buffer,sizeof(Buffer))) != 0)
    {
        if(iRet == -1)
        {
            break;
        }
        if(write(1,Buffer,iRet) != iRet)
        {
            iRet = -1;
            break;
        }
        iTotal = iTotal + iRet;
        
    }

    if(iRet == -1)
    {
        printf("Issue while reading file \n");
        printf("Error : %s\n",strerror(errno));
        close(fd);
        return -1;
    }
    

    printf("\nTotal bytes read : %lld\n",iTotal);

    close(fd);
    return 0;
}


//OUTPUT :
// $ ./bin/Assignment2_1
// Enter file Name to be opened :
// Marvellous.txt
// Data from file is :
// JAY GANESH
//
// Total bytes read : 11

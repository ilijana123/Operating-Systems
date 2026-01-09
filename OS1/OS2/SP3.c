/*Задача 3:
Да се напише C програма која ќе ја изврши 
следнава shell команда:
cat < dat.txt | wc argv[1] >> argv[2]
*/
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    int fdin;
    char znak;
    int dete;
    int procitano=1;
    int fdpipe[2],fdout;
    int size=0;

    if(pipe(fdpipe)){printf("Ne moze da se vospostavi pipe komunikacija\n");return 0;}
    dete=fork();
    if(dete==0)
    {
    //dete proces
        fdout = open(argv[2], O_RDWR);
        if(fdout==-1)
        {
            printf("Ne moze da se otvori %s\n",argv[2]);
            return 0;
        }
        close(fdpipe[1]);
        dup2(fdpipe[0],0);
        dup2(fdout,1);
        execlp("wc","wc",NULL);
        printf("Ne moze da se izvrshi wc\n");
    }
    else 
    {
        //roditel
        fdin = open("dat.txt", O_RDONLY);
        if(fdin==-1) {printf("Ne moze da se otvori dat.txt\n");return 0;}
        close(fdpipe[0]);
        dup2(fdpipe[1],1);
        dup2(fdin,0);
        execlp("cat","cat",NULL);
        printf("Ne moze da se izvrshi cat\n");
    }
    close(fdin);
    return 0;
}

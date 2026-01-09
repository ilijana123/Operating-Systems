/*Задача 4:
• Да се напише програма за решавање на 
multi-pipe начин на комуникација. Излезот од 
multi-pipe се пренесува како влез на повеќе 
процеси. 
• Да се прошири програмата така што 
наредбите ќе се задаваат од командна линија
• Решение: aud10_zad07.c
*/
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    char znak;
    pid_t P1,P2,pp1,pp2,pp3;
    int fdin;
    int fdpipe1[2],fdpipe2[2],fdpipe3[2];
    P1=fork();

    if(P1!=0)
    {
        // proces 1
        P2=fork();
        if(P2!=0){
        //proces 1
        if(pipe(fdpipe1))
        {
            printf("Ne moze da se vospostavi pipe 1 komunikacija\n");
            return 0;
        }
        pp1=fork();
        if(pp1!=0)
        {
            // roditel1
            close(fdpipe1[0]);
            dup2(fdpipe1[1],1);
            execlp("cat","cat","dat.txt",NULL);
    }
    else 
    {
        //dete1
        close(fdpipe1[1]);
        dup2(fdpipe1[0],0);
        execlp("wc","wc","-c",NULL);
    }
    }
    else 
    {
        //proces 3
        if(pipe(fdpipe3))
        {
            printf("Ne moze da se vospostavi pipe 3 komunikacija\n");
            return 0;
        }
        pp3=fork();
        if(pp3!=0)
        {
            // roditel3
            close(fdpipe3[0]);
            dup2(fdpipe3[1],1);
            execlp("cat","cat","dat.txt",NULL);
        }
        else
        {
                //dete3
                close(fdpipe3[1]);
                dup2(fdpipe3[0],0);
                execlp("grep","grep","ss_2014",NULL);
        }
    }
    }
    else 
    {
        //proces 2
        if(pipe(fdpipe2))
        {
            printf("Ne moze da se vospostavi pipe 2 komunikacija\n");
            return 0;
        }
        pp2=fork();
        if(pp2!=0)
        {
            // roditel2
            close(fdpipe2[0]);
            dup2(fdpipe2[1],1);
            execlp("cat","cat","dat.txt",NULL);
        }
         else
        {
            //dete2
            close(fdpipe2[1]);
            dup2(fdpipe2[0],0);
            execlp("ls","ls","-al",NULL);
        }
    }
    close(fdin);
    return 0;
}

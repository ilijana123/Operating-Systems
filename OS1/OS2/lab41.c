#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <fcntl.h>
int main(int argc,char *argv[])
{
    int id=atoi(argv[1]);
    pid_t dete;
    int p1[2],p2[2];
    char mem[512];
    
    if(id==1)
    {
        pipe(p1);
        dete=fork();
        if(dete>0)
        {
            //roditel proces proces1
            close(p1[0]);
            dup2(p1[1],1);
            scanf("%s",mem);
            printf("%s",mem);
            return 0;
        }
        else if(dete==0)
        {
            //dete proces2
            close(p1[1]);
            dup2(p1[0],0);
            execlp(argv[0],argv[0],"2",NULL);  
            printf("neuspesno izvrsuvanje na proces 2 ");
        }
    }
    else if(id==2)
    {
        pipe(p2);
        dete=fork();
        if(dete>0)
        {
            //roditel proces proces1
            close(p2[0]);
            dup2(p2[1],1);
            scanf("%s",mem);
            printf("%s",mem);
            return 0;

        }
        else if(dete==0)
        {
            //dete proces 2
            close(p2[1]);
            dup2(p2[0],0);
            execlp(argv[0],argv[0],"3",NULL);
            printf("neuspesno izvrsuvanje na proces 3 ");
        }
    }
    else if(id==3)
    {       
        char *p=mem;
        int brojac=0;
        while(*p)
        {
            brojac++;
            p++;
        }
        printf("Ima %d bukvi",brojac);

    }
    return 0;
}
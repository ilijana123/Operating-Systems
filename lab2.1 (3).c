#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<string.h>
#include<stdlib.h>
int main(int argc, char *argv[])
{
    pid_t tatko;
    pid_t id1;
    pid_t id2;
    int samoglaskiChild,soglaskiChild;
    if(argc!=2)
    {
       fprintf(stderr,"Potreben e tocno 1 argument\n");
       return 1;
    }
    FILE* file;
    file=fopen(argv[1],"r");
    if(!file)
    {
        perror("Greska pri otvaranjeto na datotekata");
        return 1;
    }
    char sodrzina[1001];
    size_t dolzina=fread(sodrzina,sizeof(char),1000,file);
    sodrzina[dolzina]='\0';
    fclose(file);
    id1=fork();
    if(id1==0)
    {
        int samoglaski=0;
        for(int i=0;i<strlen(sodrzina);i++)
        {
            if((sodrzina[i]>='a' && sodrzina[i]<='z')||(sodrzina[i]>='A' && sodrzina[i]<='Z'))
            {
                if(sodrzina[i]=='a' || sodrzina[i]=='e' || sodrzina[i]=='i' || sodrzina[i]=='o' ||
                sodrzina[i]=='u' || sodrzina[i]=='A' || sodrzina[i]=='E' || sodrzina[i]=='I' || 
                sodrzina[i]=='O' || sodrzina[i]=='U')
                {
                    samoglaski++;
                }
            }
        }
         exit(samoglaski);
    }
    else
    {
        id2=fork();
        int soglaski=0;
        if(id2==0)
        {
             for(int i=0;i<strlen(sodrzina);i++)
             {
                if((sodrzina[i]>='a' && sodrzina[i]<='z')||(sodrzina[i]>='A' && sodrzina[i]<='Z'))
               {
                    if(!(sodrzina[i]=='a' || sodrzina[i]=='e' || sodrzina[i]=='i' || sodrzina[i]=='o' ||
                    sodrzina[i]=='u' || sodrzina[i]=='A' || sodrzina[i]=='E' || sodrzina[i]=='I' || 
                    sodrzina[i]=='O' || sodrzina[i]=='U'))
                    {
                        soglaski++;
                    }
                 
                 }
             } 
             exit(soglaski);
        }
        else
        {
            waitpid(id1,&samoglaskiChild,0);
            waitpid(id2,&soglaskiChild,0);
            printf("Brojot na soglaski e %d\n",WEXITSTATUS(soglaskiChild));
            printf("Brojot na samoglaski e %d\n",WEXITSTATUS(samoglaskiChild));
        }
    }
    return 0;
}

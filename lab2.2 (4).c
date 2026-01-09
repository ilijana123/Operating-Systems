#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>

int main() 
{
    int K;
    printf("Vnesi go brojot na komandi koi treba da se izvrsat: ");
    scanf("%d", &K);
    getchar();
    char c;
    char command[100];
    char arg1[100], arg2[100], arg3[100];
    pid_t pid[K];
    int status;
    int i=0;
   
    for(i=0;i<K;i++)
    {
    	printf("Vnesi ja %d komanda: \n", i + 1);
    	scanf("%s",&command);
        printf("Vnesi go prviot argument za komanda %d: \n", i + 1);
        scanf("%s", &arg1);
        printf("Vnesi go vtoriot argument za komanda%d: \n", i + 1);
        scanf("%s", &arg2);
        printf("Vnesi go tretiot argument za komanda %d: \n", i + 1);
        scanf("%s", &arg3);
        pid[i] = fork();
        srand(time(NULL));
        if (pid[i] == 0) 
        {
            int T = rand()%10 + 1;
            printf("Deteto %d ja izvrsuva komanda %d posle spienje od %d sekundi\n", getpid(), i + 1, T);
            sleep(T);
            execlp(command,command,arg1,arg2,arg3,NULL);
            printf("%s",command);
            exit(0);
        }
    }
    for (i = 0; i < K; i++) 
    {
        wait(NULL);
    }
    printf("Site deca procesi se zavrseni\n");
    return 0;
}

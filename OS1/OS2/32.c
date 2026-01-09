
/*2. Да се овозможи pipe комуникација помеѓу два процеси. Едниот процес од тастатура чита текст и преку
pipe го испраќа до другиот процес. Другиот процес од pipe го чита текстот и го запишува во меморија.
Потоа, другиот процес чита текст од датотека „kluc.out“ го чита клучот со кој треба да ја декодира меморијата. Дете процесот има 3 обиди да јаdat.txt“ и ги споредува двата текстови дали се исти
(текстот од pipe и текстот од датотеката). Резултатот од споредбата го печати на екран.Напомена: 
Забрането е користење на системските повици read/write
Решение:
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
*/
int main()
{
    int p[2],fd,pom;
    pid_t dete;
    char tekst[100],nov[100];
    pipe(p);
    dete = fork();
    if(dete ==0)
    {
        // dete proces
        fd = open('dat.txt',O_RDONLY);
        close(p[1]);
        dup2(0,pom);
        dup2(p[0],0);
        scanf("%s",tekst);
        dup2(fd,0);
        scanf("%s",nov);
        if(strcmp(nov,tekst)==0)
        {
        printf("Tekstovite se isti");
        }
        else 
        {
            printf("Tekstovite ne se isti");
        }
        } 
        else 
        {
            // roditel proces
            close(p[0]);
            dup2(p[1],1);
            scanf("%s",tekst);
            printf("%s",tekst);
    }
 return 0;
}
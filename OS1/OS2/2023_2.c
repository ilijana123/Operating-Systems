/* 1.Да се напише програма во С програмскиот јазик за pipeline извршување на процеси. На почеток,
програмата дозволува внесување на вредност Х од тастатура, притоа треба да се креираат Х процеси кои
што ќе комуницираат преку pipeline (Х не повеќе од 10). Наредбите се без аргументи и се внесуваат од
тастатура, така што, првата внесена наредба од тастатура е првиот процес, втората наредба е вториот
процес и т.н. Секој нареден процес, комуницира со следниот преку pipeline, така што чита од
претходниот процес, печати во следниот процес (првиот процес – наредба чита од тастатура, додека
последниот процес печати на екран).
2.Бонус: Да се внесе во првиот процес дополнителна вредност Y која, доколку има вредност 0, тогаш
pipeline е стандарден, но, доколку Y е различно од 0, тогаш секоја наредба од pipeline-от, исто така да
печати и на екран и во десниот pipeline (слично на shell наредбата tee).
Пример:
./zadaca
3
ls
cat
wc
Резултатоттреба да ја реализира следнава shell наредба: ls | cat | wc
*/
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <string.h>
#include <sys/errno.h>
int main(int argc, char **argv)
{
    int p[9][2];
    int x, i,y;
    char n[10][30];
    pid_t dete;
    scanf("%d", &x);

    for (i = 0; i < x; i++)
    {
        scanf("%s", n[i]);
    }

    for (i = 0; i < x - 1; i++)
    { // kreirame deca procesi koi kreiraat deca procesi za da se odrzi roditel-dete relacijata
        pipe(p[i]);
        dete = fork();
        if (dete > 0)
        {
            break;
        }    
    }

    if(i!=0){
        dup2(p[i-1][0],0);
    }
    if(i != x-1){
        if(y!=0){
            dete = fork();
            if(dete == 0){
                execlp(n[i],n[i],NULL);
            }
            else{
                dup2(p[i][1],1);
                execlp(n[i],n[i],NULL);
            }
        }
        else{
            dup2(p[i][1],1);
            execlp(n[i],n[i],NULL);
        }
    }




    if (i != (x - 1)) // ne sme vo posledniot sto treba da zapise na ekran
    {
        dup2(p[i][1], 1);
    }
    else if (i != 0) // ne sme vo prviot sto treba da procita od tastatura
    {
        dup2(p[i - 1][0], 0);
    }
    execlp(n[i], n[i], NULL);
    return 0;
}

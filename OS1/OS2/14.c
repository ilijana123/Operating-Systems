/*4. Да се напише програма во С која што ќе комуницира со дете процес преку две pipe комуникациски
точки. Првата комуникациска точка е од насока од родителот кон детето, а втората обратно.
Родител процесот, од тастатура, чита одредена низа од знаци и истата ја праќа до дете процесот,
притоа му сигнализира дека има податоци во едниот pipe. Дете процесот, треба да ја земе низата од
знаци, да изброи колку последователно има букви (десно од тековната има буква) и кога ќе заврши
со проверката, печати на екран и му кажува на родител процесот преку вториот pipe дека може да
прати податоци преку првиот pipe. Читањето од цевката и запишувањето во истата да се прави со
printf и scanf.*/
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main()
{
    int pipe1[2],pipe2[2],brojac=0;
    char c;
    int kopija;
    pid_t dete; 
    char memorija[512],*p;
    pipe(pipe1);
    pipe(pipe2);
    dete = fork();
    if(dete ==0)
    {
        dup2(1,kopija);
        close(pipe1[1]);
        close(pipe2[0]);
        dup2(pipe1[0],0);
        dup2(pipe2[1],1);
        while(1)
        {
            scanf("%c",&c);
            if(c=='0'){sleep(1);}
            else 
            {
                printf("0");
                brojac=0;
                scanf("%s",memorija);
                p = memorija;
                while(*p)
                {
                    if(isAlpha(*p)&&isAlpha(*(p+1))){brojac++;}
                    p++;
                }
                write(kopija,itoa(brojac),strlen(itoa(brojac)));
                printf("1");
            }
        }
    }
    else 
    {
        dup2(0,kopija);
        close(pipe2[1]);
        close(pipe1[0]);
        dup2(pipe2[0],0);
        dup2(pipe1[1],1);
        printf("0");
        read(kopija,memorija,100);
        printf("1");
        printf("%s",memorija);
        while(1)
        {
            scanf("%c",&c);
            if(c=='0')
            {sleep(1);}
            else 
            {
                printf("0");
                read(kopija,memorija,100);
                printf("1");
                printf("%s",memorija);
            }
        }
    }
    return 0;
}
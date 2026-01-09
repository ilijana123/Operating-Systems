//Непознат број на процеси читаат од мемориски мапирана датотека. Секој процес како аргумент од командна линија го добива името на
 //датотеката што треба да ја мапира. Датотеката што ја мапираат процесите содржи позитивни 100 (цели) броеви. Секој процес треба да
  //генерира број од 0 до 99 користејќи ја rand()%100 функцијата. Бројот што се генерира е индексот на елементот (бројот) од мапираната
   //меморија што треба да се прочита. 
//Процесите завршуваат кога ќе бидат прочитани сите броеви. Секој процес чита број го означува како прочитан и оди на следниот број.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<unistd.h>
#include <sys/wait.h>
int main(int argc, char *argv[])
{
    char dat="dat.txt";
    int fd;
    if(argc!=2)
    {
        printf("Nema dovolen broj na argumenti\n");
        return 0;
    }
    if(fd=open("dat.txt",O_RDONLY)==-1)
    {
        printf("Neuspesno otvaranje na datotekata\n");
        return 0;

    }
    char *mem;
    me1=mmap(NULL,100*sizeof(int),PROT_READ,MAP_SHARED,fd,0);
    if(mem==MAP_FAILED)
    {
        printf("Neuspesno mapiranje na memorijata\n");
        return 0;
    }
    while(1)
    {
        int index=rand()%100;
        if(mem[index]>=0)
        {
            printf("Proces %d  cita %d od indeks %d",getpid(),mem[index],index);
            mem[index]=-1; //se oznacuva kako procitano
            int all_read=1;
            for(int i=0;i<100;i++)
            {
                if(mem[i]>=0)
                {
                    all_read=0;
                    break;
                }
            }
            if(all_read)
            {
                break;
            }
        }
    }
    return 0;
}
void generate_random_numbers(int *numbers,int num_elements)
{
    for(int i=0;i<num_elements;i++)
    {
        numbers[i]=rand()%100;
    }
}
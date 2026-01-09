/*2. Да се напише С програма за работа со комуникација помеѓу два или повеќе процеси. Првиот (главен)
процес комуницира со останатите процеси преку две комуникациски точки. Првата комуникациска
точка се воспоставува со помош на заедничка меморија со клуч 1234 и служи за испраќање на наредби и
синхронизирање со останатите процеси. Втората комуникациска точка се воспоставува со мемориско
мапирање на датотеката dat.txt. Втората комуникациска точка се користи за испраќање на податоци кои
што се потребни на командата. Форматот на командата што ја праќа првиот процес преку првата
комуникациска точка е: име_на_наредба дали_има_аргументи број_на_инстанци.Најпрво се праќа
името на наредбата (shell команда), потоа се праќа 0 или 1 за тоа дали има или нема аргументи, и на крај
се праќа бројка (од 1 до 9) која кажува колку пати треба да се изврши оваа наредба. Кога сите инстанци
на наредбата се отпочнати со извршување, главниот процес од тастатура вчитува ново име на наредба,
дали има аргументи и број на инстанци. Доколку наредбата има аргументи, тогаш истите се праќаат
преку втората комуникациска точка.
Втората програма, комуницира преку двете комуникациски точки со главниот процес, гледа дали има
поставено наредба и аргументи, ја извршува наредбата, го намалува бројот на инстанци и чека да има
нова наредба за извршување. Втората програма прави само едно извршување на наредбата, но повеќе
инстанци на втората програма повеќе пати ја извршуваат наредбата.Да се обезбеди механизам за
сигнализација на процесите кога се завршени сите наредби да се постави нова наредба и да се изврши од
страна на процесите што веќе ја завршиле претходната наредба и чекаат нова наредба.*/
#include <stdio.h>     
#include <stdlib.h>     
#include <string.h>     
#include <sys/types.h>  
#include <sys/ipc.h>    
#include <sys/shm.h>    
#include <sys/mman.h>   
#include <fcntl.h>     
#include <sys/wait.h>
int main(int argc, char *argv[])
{
    char naredba[30];
    char argumenti[30];
    int deca[9];
    char pom[6];
    int d;
    char instanci[5];
    int inst;
    int id = atoi(argv[1]);
    key_t kluc = 1234;
    char *shm,*mm;
    int idshm=shmget(kluc, 1024,MAP_SHARED);
    shm=shmat(idsh,NULL,0);
    int fd = open("dat.txt",O_RDWR);
    mm = mmap(NULL,1024,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    if(id==1)
    {
        // prv proces
        shm[0]='0';
        while(1){
        if(shm[0]!='0'){ sleep(1);}
        else {
        printf("vnesi naredba");
        scanf("%s",naredba);
        printf("Dali ima argumenti");scanf("%d",&d);
        if(d){
        printf("vnesi gi argumentite"); scanf("%s",argumenti);
        }
        printf("vnesi broj na instanci od 1 do 9");scanf("%c",&instanci); // scanf("%d",&inst); instanci=itoa(inst);
        strcat(shm+1,naredba);
        pom[0]=' ';
        pom[1]= d ? '1':'0';
        pom[2]= ' ';
        pom[3]=instanci; // 
        pom[4]=' '; // 
        pom[5]=0;
        strcat(shm,pom);// 0ls 0 8 \0 // strcat(shm,instanci);
        if(d) {strcpy(mm,argumenti);}
        shm[0]='1';
        }
        }
    }
    else 
    {
        // vtor proces
        while(1){
        if(shm[0]!='1')
        { 
            sleep(1);
        }
        else 
        {
            char *p = shm+1;
            int i=0;
            while(*p!=' ')
            {
                naredba[i]=*p;
                i++;
                p++;
            }
            d = *(p+1);
            instanci=*(p+3); // inst = atoi(p+3);
            int k = instanci-'0';
            for(i=0;i<k;i++)
            {
                deca[i]=fork();
                if(deca[i]==0)break;
            }
            if(i<k)
            {
                // dete proces
                if(d)
                {
                    execlp(naredba,naredba,NULL);
                }
                else 
                {
                    execlp(naredba,naredba,mm,NULL);
                }
            }
            else 
            {
                // roditel proces 2
                while(i)
                {
                    wait(NULL);
                    i--;
                }
                shm[0]='0';
            }
        }
    }
    }
 return 0;
}
/*1. Да се напише С програма која работи со процеси и меѓупроцесна комуникација. Главниот процес, како
аргументи од командна линија, добива наредба со аргументи која треба да ја изврши. Потоа, преку
тастатура се внесува колку пати треба да се изврши соодветната наредба Z. Главниот процес креира Z деца
процеси колку што треба да се изврши наредбата, притоа секој еден од деца процесите ја извршува
наредбата еднаш. Иако деца процесите се креираат и се извршуваат паралелно, сепак треба да се овозможи
механизам каде деца процесите ќе се чекаат помеѓу себе т.е. ќе се извршуваат сериски. Главниот процес
треба да брои колку време им требало на деца процесите да завршат со извршување. Комуникацијата
помеѓу деца процесите и синхронизацијата за да се постигне сериско извршување да се изведе со помош на
заедничка (shared) меморија. 
Пример: 
./prva wc -c -l -d
*/

#include<stdio.h>
int main(int argc, char *argv[])
{
    int i,Z,id;
    key_t kluc = 1234;
    int sekundi =0;
    int cekaj=0;
    printf("Vnesi ja vrednosta na Z");
    scanf("%d",&Z);
    pid_t deca[Z];
    char *mem;
    id = shmget(kluc,1,  0644 | IPC_CREAT);
    if(id==-1){
    printf("neuspesno dobivanje pristap do memorijata");return 0;
    }
    mem=shmat(id,NULL,0);
    mem[0]=0;
    for(i=1;i<=Z;i++)
    {
        deca[i-1]=fork();
        if(deca[i-1]==0)
        {
            break;
        }   
    }
    if(i>Z)
    {
        // roditel
        while(cekaj<Z)
        {
            cekaj++;
            mem[0]=cekaj;
            while(waitpid(dete[cekaj-1],0,WNOHANG)!=dete[cekaj-1])
            {
                sleep(1);// sleep (1000)
                sekundi++;
            }    
        }
        printf("na decata im trebaa %d sekundi da zavrshat",sekundi);
    }
    else
    {
        // deca 1-Z
        id = shmget(kluc,1,  0644);
        if(id==-1)
        {
            printf("neuspesno dobivanje pristap do memorijata");
            return 0;
        }
        mem=shmat(id,NULL,0);
        while(mem[0]!=i)
        {
            sleep(1);
        }
        execvp(argv[1],&argv[1]);
    }
  return 0;  
}
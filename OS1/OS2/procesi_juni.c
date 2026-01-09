/*Да се напише програма во C програмскиот јазик каде како аргументи (од командна линија) добива 
најпрво бројка Х, а потоа листа од команди (без аргументи). Програмата треба да ги изврши во посебни 
процеси секоја една од командите. Доколку бројот на команди е помал од 5, тогаш се извршуваат сериски 
(прво првата, па откако ќе заврши втората се извршува третата и т.н.) притоа првата команда чека Х 
секунди пред да почне да се извршува, останатите не чекаат туку веднаш по претходната почнуваат со 
извршување. Доколку бројот на команди е 5 или повеќе, тогаш сите команди почнуваат паралелно да се 
извршуваат, така што секоја од командите чека Х секунди пред да се изврши. Без разлика како ќе отпочнат 
со извршување командите, излезот од секоја команда да се редиректира во датотека со име исто како и 
бројот на процесот што се извршува командата со наставка .txt (пример: доколку бројот на процесот е 1567, 
тогаш тој процес излезот го редиректира кон датотека со име “1567.txt”). На крај, главниот процес ја печати 
содржината од датотеките што се креирани од процесите на екран.*/

#include <stdio.h>
int main(int argc, char *argv[]){

int X = atoi(argv[1]);
int serial=(argc - 2) < 5; // -2 zatoa sto ima 2 vishok argumenti, nultiot shto e imeto na programata i prviot sho e X, preostanuvaat argc-2 naredbi

int brNaredbi = argc-2;
pid_t dete;
pid_t deca[100];
int i;
char output_dat[30];

if(serial){
  for(i=0;i<brNaredbi;i++){
    dete = fork();
    if(dete==0)break;
    else {waitpid(dete);deca[i]=dete;}// ceka tatkoto pred da kreira drugoto dete za da se ovozmozi serisko izvrshuvanje
  }
  if(dete==0){
    // dete proces
    int id = getpid();
  itoa(id,output_dat,10); // od integer vo string
  strcat(output_dat,'.txt'); // dodavanje .txt
  int fd = open(output_dat,O_WRONLY);
  dup2(fd,1); // se sto ke zapise dete procesot da odi vo taa datoteka
    if(i==0){sleep(X);}// ako e prvoto dete
    execlp(argv[i+2],argv[i+2],NULL);
  }else {deca[i]=dete;}
}else {
  for(i=0;i<brNaredbi;i++){
    dete = fork();
    if(dete==0)break;
  }
  if(dete==0){
    // dete proces
  int id = getpid();
  itoa(id,output_dat,10); // od integer vo string
  strcat(output_dat,'.txt'); // dodavanje .txt
  int fd = open(output_dat,O_WRONLY);
  dup2(fd,1); // se sto ke zapise dete procesot da odi vo taa datoteka
    sleep(X);
    execlp(argv[i+2],argv[i+2],NULL);
  }
}
for(i=0;i<brNaredbi;i++){
  waitpid(deca[i]); // proveri dali zavrshilo, ako se uste raboti pocekaj go, ako e zavrsheno nema da blokira 
  itoa(deca[i],output_dat,10); // od integer vo string
  strcat(output_dat,'.txt'); // dodavanje .txt
  dete = fork();
  if(dete>0){execlp('cat','cat',output_dat,NULL);}// prikazi go na ekran, moze i na drug nacin ne mora vaka
}
return 0;
}
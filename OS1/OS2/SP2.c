/*Задача 2:
Да се напише програма во „C“ која ќе овозможи паралелизирање на методот 
„концепт на цевки“. Програмата треба да добие на влез информации кои треба 
да ги процесира и истите да ги раздели на 3 (дете) процеси кои ќе работат 
паралелно. Програмата како аргумент од командна линија ја добива командата 
која треба да ја паралелизира. Да се користи стандарден концепт на цевки 
(pipe) и/или пренасочување.
*/
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
char memorija[1024];
int golemina(int fd){
int g=0,i=0,pom;
pom=read(fd,memorija,1024);
if(pom<0) return -1;
return pom;
}
int main(int argc, char *argv[])
{
       pid_t dete1;
       pid_t dete2;
       pid_t dete3;
       int mypipe[2];
       int fd=0,broj,kolku;
mode_t rezim = (S_IRWXU|S_IRWXG|S_IRWXO);
	if(dup2(0,fd)==-1){printf("Neuspesno kreiranje na duplikat\n"); return 0;}	
	printf("Golemina na vlezna niza %d\n",kolku=golemina(fd));

dete1 = fork();
if(dete1==0){
	if((broj=open("temp.txt",O_WRONLY|O_CREAT,rezim))==-1) {printf("Nemozam da otvoram temp.txt za zapisuvanje\n");return 0;}
	write(broj,memorija,kolku/3);	
	close(broj);
if((broj=open("temp.txt",O_RDONLY))==-1) {printf("Nemozam da otvoram temp.txt za citanje");return 0;}
	if(dup2(broj,0)==-1){printf("Neuspeav kreiranje duplikat za prviot proces\n"); return 0;}
	execvp(argv[1],&argv[1]);
	printf("Povikot 1 ne uspea\n");

}
else{
dete2=fork();
if(dete2==0){
if((broj=open("temp2.txt",O_WRONLY|O_CREAT,rezim))==-1) {printf("Nemozam da otvoram temp2.txt za zapisuvanje\n");return 0;}
	write(broj,&memorija[kolku/3],kolku/3);	
	close(broj);
if((broj=open("temp2.txt",O_RDONLY))==-1) {printf("Nemozam da otvoram temp2.txt za citanje\n");return 0;}
if(dup2(broj,0)==-1){printf("Nemozam da kreiram duplikat za vtoriot proces\n"); return 0;}
	execvp(argv[1],&argv[1]);
	printf("Povikot 2 ne uspea\n");

}
else{
dete2=fork();
if(dete2==0){
if((broj=open("temp3.txt",O_WRONLY|O_CREAT,rezim))==-1){printf("Nemozam da otvoram temp3.txt za zapisuvanje\n");return 0;}
	write(broj,&memorija[(kolku*2)/3],kolku-((kolku/3)*2));	
	close(broj);
if((broj=open("temp3.txt",O_RDONLY))==-1) {printf("Nemozam da otvoram temp3.txt za citanje\n");return 0;}
if(dup2(broj,0)==-1){printf("Nemozam da kreiram duplikat za tretiot proces\n");return 0;}
	execvp(argv[1],&argv[1]);
	printf("Povikot 3 ne uspea\n");

}

}
}
	return 0;
     }

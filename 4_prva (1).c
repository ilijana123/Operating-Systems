#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[]){

	if(argc < 2){
		printf("Nema kluch\n");
		return 0;	
	}	

	key_t kluc;
	int idmem;
	char *mem;	
	
	kluc = atoi(argv[1]);	
	
	pid_t dete;
	dete = fork();
	
	if(dete == 0){

		sleep(1);
		
		idmem = shmget(kluc, 100, 0);
		if(idmem < 0)return 0;
	
		mem = shmat(idmem, 0, 0);
		while(1){
			if(mem[0] == '1'){						
				int t = system(mem + 1);
				mem[0] = '0';		
			}			
			sleep(1);
		}
		shmdt(mem);
		
	}
	else {
		
		idmem = shmget(kluc, 100, IPC_CREAT | 0666);		
		if(idmem < 0)return 0;
	
		int br = 0;
		int propushteni = 0;
		char buffer[5][50];
		char komanda[50];

		mem = shmat(idmem, 0, 0);
		
		mem[0] = '0';		

		while(1){
			int t = scanf("%s",komanda);
			if(strcmp(komanda, "stop") == 0)break;

			if(mem[0] == '0'){

				if(br > 0){
					strncpy(mem+1, buffer[br-1], strlen(buffer[br-1]));
					br--;			
					mem[strlen(buffer[br-1]) + 1] = '\0';
					mem[0] = '1';

					strncpy(buffer[br++], komanda, strlen(komanda));
				}			
				else{ 
					strncpy(mem+1, komanda, strlen(komanda));			
					mem[strlen(komanda) + 1] = '\0';
					mem[0] = '1';
				}
			}
			else { 
				if(br == 5){ 
					propushteni++;			
				}
				else{
					strncpy(buffer[br++], komanda, strlen(komanda));			
				}
			}
			
		}	
	
		shmdt(mem);	
		shmctl(idmem, IPC_RMID, 0);
		
		kill(dete, -9);

		printf("Propushtiv %d naredbi\n",propushteni);

		return 0;	
	}	

}

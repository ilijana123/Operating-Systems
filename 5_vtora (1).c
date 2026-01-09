#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

int main(int argc, char *argv[]){

	int idp = atoi(argv[1]);
	
			
	if(idp == 1){
	
			printf("Vnesuvaj tekst i \\0 za kraj\n");
			
			char mem[100];
			int i = 0;	
		
			while(1){			
				scanf("%c",&mem[i++]);
				if( (i > 2) && (mem[i-1] == '0') && (mem[i-2] == '\\') )break;
			}
			mem[i-2] = '\0';
			
			key_t kluc = atoi(argv[2]);
			int idmem;
			char *m;
		
			idmem = shmget(kluc, 100, IPC_CREAT | 0666);
			m = shmat(idmem, 0, 0);
		
			strncpy(m, mem, strlen(mem));

			shmdt(m);
		
	}
	else if(idp == 2){
		
			char *mem;
			key_t kluc = atoi(argv[2]);
			int idmem;
		
			idmem = shmget(kluc, 100, 0);
			mem = shmat(idmem, 0, 0);
		
			char *mem2;
			int fd = open(argv[3], O_RDWR);
			mem2 = mmap(NULL, 100, PROT_WRITE, MAP_SHARED, fd, 0);	
	
			for(int i = 0; i < strlen(mem); i++){
				mem2[i] = mem[i];
			}					

			munmap(mem2, 100);
			shmdt(mem);
			shmctl(idmem, IPC_RMID, 0);	
	}
	else{
			char *mem;			
			int fd = open(argv[3], O_RDONLY);
			mem = mmap(NULL, 100, PROT_READ, MAP_SHARED, fd, 0);	
			
			int kolku = 0;
			for(int i = 0; i < strlen(mem); i++){
				if(mem[i] == ' ') kolku++;
			}			
			
			printf("%d prazni mesta",kolku);

			munmap(mem, 100);
		
	}

}

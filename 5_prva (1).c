#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]){

	int idp = atoi(argv[1]);
	int p1[2], p2[2];
	
	pipe(p1);
	pipe(p2);
	
			
	if(idp == 1){
	
			printf("Vnesuvaj tekst i \\0 za kraj\n");
			
			char mem[100];
			int i = 0;	
		
			while(1){			
				scanf("%c",&mem[i++]);
				if( (i > 2) && (mem[i-1] == '0') && (mem[i-2] == '\\') )break;
			}
			mem[i-2] = '\0';

			close(p1[0]);
			dup2(p1[1] ,1);
			
			printf("%s",mem);
		
	}
	else if(idp == 2){
		
			char m[100];

			close(p1[1]);
			dup2(p1[0], 0);
			close(p2[0]);
			dup2(p2[1], 1);

			scanf("%s",m);			
			printf("%s",m);
	
	}
	else{
			close(p2[1]);
			dup2(p2[0], 0);

			char mem[100];

			scanf("%s",mem);

			int kolku = 0;
			for(int i = 0; i < 100; i++){
				if(mem[i] == ' ')kolku++;
			}
		
			printf("Najdeni se %d prazni mesta\n",kolku);
	}

return 0;
}

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {
    if(argc < 2) {
        //ako nema argumenti od komandna linija, izvrsi gi site 3 komandi
        //kreiraj gi pipe-ovite
        int pipefd1[2], pipefd2[2];
        if(pipe(pipefd1)) {
            fprintf(stderr, "Greska pri kreiranjeto na pipe.\n");
            return -1;
        }
        if(pipe(pipefd2)) {
            fprintf(stderr, "Greska pri kreiranjeto na pipe.\n");
            return -1;
        }
        pid_t p2, p3;
        if((p2 = fork()) < 0) {
            fprintf(stderr, "Greska pri kreiranje na noviot proces.\n");
            return -2;
        }
        if(p2 != 0) {
            //komanda 1
            close(pipefd1[0]); //zatvori go delot od prviot pipe za citanje
            //go prenasocuvame stdout vo fd na pipe-ot za zapisuvanje
            if(dup2(pipefd1[1], 1) < 0) {
                fprintf(stderr, "Greska pri prenasocuvanje.\n");
                return -3;
            }
            execlp(argv[0], argv[0], "1", NULL); //izvrsi ja komanda 1
        } else {
            //komanda 2
            close(pipefd1[1]); //zatvori go delot od prviot pipe za zapisuvanje
            //go prenasocuvame stdin kon fd od prviot pipe za citanje
            if(dup2(pipefd1[0], 0) < 0) {
                fprintf(stderr, "Greska pri prenasocuvanje.\n");
                return -3;
            }
            if((p3 = fork()) < 0) {
                fprintf(stderr, "Greska pri kreiranje na noviot proces.\n");
                return -2;
            }
            if(p3 != 0) {
                close(pipefd2[0]); //zatvori go delot od vtoriot pipe za citanje
                //go prenasocuvame stdout kon fd na vtoriot pipe za zapisuvanje
                if(dup2(pipefd2[1], 1) < 0) {
                    fprintf(stderr, "Greska pri prenasocuvanje.\n");
                    return -3;
                }
                execl(argv[0], argv[0], "2", NULL); //izvrsi ja komanda 2
            } else {
                //komanda 3
                close(pipefd2[1]); //zatvori go delot od vtoriot pipe za zapisuvanje
                //go prenasocuvame stdin kon fd na vtoriot pipe za citanje
                if(dup2(pipefd2[0], 0) < 0) {
                    fprintf(stderr, "Greska pri prenasocuvanje.\n");
                    return -3;
                }
                execl(argv[0], argv[0], "3", NULL); //izvrsi ja komanda 2
            }
        }
        
    } else {
        //izvrsi gi site programi
        char tekst[101]; //za tekstot sto kje se cita/zapisuva od procesite
        int id = atoi(argv[1]); //zemi go id-to na procesot
        if(id == 1) {
            //procitaj tekst so fgets od stdin
            fgets(tekst, 100, stdin);
            //sega so printf string-ot kje se zapise vo prviot pipe
            printf("%s", tekst);
        } else if(id == 2) {
            //procitaj go zapisaniot tekst vo prviot pipe
            fgets(tekst, 100, stdin);
            //sega so printf string-ot kje se zapise vo vtoriot pipe
            printf("%s", tekst);
        } else if(id == 3) {
            //procitaj go zapisaniot tekst vo vtoriot pipe
            fgets(tekst, 100, stdin);
            //izbroj gi praznite mesta
            int prazni_mesta = 0;
            for(int i = 0; i < 100 && tekst[i] != '\0'; i++) {
                if(tekst[i] == ' ') prazni_mesta++;
            }
            printf("Vo tekstot imase %d prazni mesta.\n", prazni_mesta);
        }
    }
    
    return 0;
}

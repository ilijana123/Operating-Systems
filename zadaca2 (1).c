#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <ctype.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int fd = open("/dev/ured", O_RDWR);
    if(fd < 0) {
        fprintf(stderr, "Greska pri otvoranje na uredot za citanje i zapisuvanje.\n");
        return -1;
    }
    char buf_read[1000];
    char buf_write[101] = "Probna poraka.";
    int kolicina = strlen(buf_write) + 1;
    if(write(fd, buf_write, kolicina) < 0) {
        fprintf(stderr, "Greska pri zapisuvanje na uredot.\n");
        return -2;
    }
    printf("Vo uredot zapisav: %s\n", buf_write);
    if(read(fd, buf_read, kolicina) < 0) {
        fprintf(stderr, "Greska pri citanje od uredot.\n");
        return -3;
    }
    printf("Od uredot procitav: %s\n", buf_read);
    /*char buf[10000];
    for(int i = 0; i < 9990; i++) buf[i] = '0';
    if(write(fd, buf, 9990) < 0) {
        fprintf(stderr, "Greska pri zapisuvanje na uredot.\n");
        return -2;
    }
    if(read(fd, buf, 10000) < 0) {
        fprintf(stderr, "Greska pri citanje od uredot.\n");
        return -3;
    }
    if(write(fd, buf_write, kolicina) < 0) {
        fprintf(stderr, "Greska pri zapisuvanje na uredot.\n");
        return -2;
    }
    printf("Vo uredot zapisav: %s\n", buf_write);
    if(read(fd, buf_read, kolicina) < 0) {
        fprintf(stderr, "Greska pri citanje od uredot.\n");
        return -3;
    }
    printf("Od uredot procitav: %s\n", buf_read);*/
    close(fd);
    return 0;
}

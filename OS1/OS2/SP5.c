/*Да се напише програма во C за делење на 
датотека во помали датотеки. Со помош на 
printf да се подели датотеката (зададена 
преку argv[1]) на N еднакви делови и истите 
да се сместат во датотеки (зададени преку 
argv[2…]). Да се користат функции за 
редирекција.*/
int main(int argc,char *argv[])
{
    int N=argc-2;
    char buff[512];
    int size=0;
    int s,chunk;
    int fd=open(argv[1],O_RDONLY);
    while((s=read(fd,buf,512))==512)
    {
        size+=s;
    }
    size+=s;
    close(fd); //chunk
    int fd=open(argv[1],O_RDONLY);
    chunk=size/N;
    for(int i=0;i<N;i++)
    {
        int f=open(argv[i+2],O_CREAT|O_WRONLY,0666);
        dup2(f,1);
        char b[chunk];
        read(f,b,chunk);
        printf("%s",b);
    }
}
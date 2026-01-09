/*(15 поени) Да се синхронизира играњето на игра со карти со N играчи. Играчите, еден по еден 
влечат карта од еден шпил, притоа двајца или повеќе играчи не смеат истовремено да извлечат 
карта. Играта прекинува и почнува од почеток доколку еден од играчите не собере 4 карти со 
иста бројка, или доколку не се испразни шпилот. Победникот или играчот што последен ќе 
извлече карта ги известува сите останати да ги вратат картите назад. 
За влечење на карта може да се користи (rand()*100)%13. Доколку картите со таква бројка се 
сите извлечени, повторно се извлекува карта.*/
int main(int argc, char *argv[])
{
    int d1=0,d2=0;
    int init=1;
    char *mem;
    int i,fd;
    for(i=0;i<4;i++)
    {
        pid_t dete=fork();
        if(dete==0){break;}
    }
    fd=open(argv[1],O_RDWR);
    mem=mmap(NULL,14,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    while(1)
    {
        if(i==4)//samo roditel kje stigne do 4
        {
            if(init || mem[0]==5)
            {
                init=0;
                mem[0]=1;
                for(int j=1;j<13;j++)
                {
                    mem[j]=4;
                }
                mem[0]=0;
            }

            sleep(1);
        }
        else
        {
            if(mem[0]==0)
            {
                mem[0]=1;
                while(1)
                {
                    int r=rand()%13+1;
                    if(mem[r]>0)
                    {
                        d1++;
                        break;
                    }
                    else{
                        d2++;
                    }
                }
                mem[0]=0;
                if(proveri(mem)==1)
                {
                    mem[0]=2;
                    printf("Izvlekov %d,neuspesno %d",d1,d2);
                    d1=d2=0;
                }
                else if(mem[0]==1)
                {
                    sleep(1);
                }
                else
                {
                    mem[0]++;
                    printf("Izvlekov %d,neuspesno %d",d1,d2);
                    while(1)
                    {
                        if(mem[0]==5){ sleep(1);}
                    }
                    d1=d2=0;
                }
            }
        }
    }
    
}

int proveri(char *nesto){
    for(int i=0;i<=13;i++){
        if(nesto[i] != 0){
            return 0;
        }
    }
    return 1;
}
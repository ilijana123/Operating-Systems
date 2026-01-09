/*Да се напише драјвер за комуникација со уред. Уредот има меморија од 10КВ, поделена
во два дела (6 КВ се за читање и запишување, 4 КВ се резервирани за дополнително
користење). Податоците во меморијата се запишуваат од лево на десно и доколку нема
слободна меморија, не се запишува ништо. Доколку корисникот се обиде да запише N
Бајти меморија, тие ги запишува во слободниот простор во кој нема веќе запишано
меморија. Доколку има помалку од N бајти слободна меморија, тие податоци воопшто
не се запишуваат во уредот. Читањето од уредот се прави од лево на десно, така што
доколку корисникот се обиде да прочита N бајти од уредот, се читаат последните
запишани N бајти во уредот почнувајќи од последниот. Доколку има преостанато
помалку од N бајти за читање, тогаш се враќаат само преостанатите бајти. Кога ќе се
прочитаат N (или помалку од N бајти) од уредот, истите се бришат (т.е. се поставуваат
како слободни за запишување).*/

char mem[6*1024];
char dop[4*1024];
int w;
int flag;

static int r_init(void)
{
    w=0;
    flag=0;
    register_chrdev(60,"primer1",&myfops);
    return 0;
}
static int r_exit(void)
{
    unregister_chrdev(60,"primer1");
}
ssize_t read(file *f,char *buff,size_t count,...)
{
    int z;
    if(flag==0)
    {
        if(w>=count)
        {
            z=count;
        }
        else 
        {
            z=w;
        }
        copy_to_user(buff,(mem+w)-z,z);
        w-=z;   
    }
    else 
    {
        if(w>=count)
        {
            z=count;
            copy_to_user(buff,(dop+w)-z,z);
            w-=z;
        }
        else 
        {
            copy_to_user(buff,dop,w);
            z=count-w;
            w=6*1024;
            copy_to_user(buff,mem+w-z,z);
            w-=z;
            flag=0;
        }    
    }
}


}
ssize_t write(file *f,char *buff,size_t count,...)
{
    int z;
    if(flag==0)
    {
        if((6*1024-w)>=count)
        {
            copy_from_user(mem+w,buff,count);
            w+=count;
        }
        else 
        {
            z=6*1024-w
            if(z+4*1024<count)
            {
                return 0;
            }
            copy_from_user(mem+w,buff,z);
            flag=1;
            copy_from_user(dop,buff+z,count-z);
            w=count-z;
        }
    }
    else 
    {
        if(4*1024-w>=count)
        {
            copy_from_user(dop+w,buff,count);
            w+=count;
        }
        else 
        {
            return 0;
        }
    }
}
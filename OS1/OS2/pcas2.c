/*. (30 поени) Да се напише драјвер за комуникација со уред. Уредот има меморија од 10КВ, од која 
што првата половина се користи за читање, додека пак втората половина за запишување. 
Податоците во меморијата се запишуваат/читаат во вид на кружен бафер. Доколку корисникот 
се обиде да прочита од уредот N бајти, тогаш драјверот ги чита првите N бајти од уредот. При 
следното читање на M бајти од страна на корисникот, драјверот ги чита бајтите од N+1 до 
N+M+1. Доколку стигне до крај на меморијата, драјверот почнува од почеток да чита. 
Податоците се запишуваат во меморијата на истиот начин.*/
#include<linux/module.h>
#include<linux/init.h>
#include"zadaca1.h"
#ifndef _MY_DEVICE_H
#define _MY_DEVICE_H
#include <linux/fs.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <asm/current.h>
#include <asm/segment.h>
#include <asm/uaccess.h>
char memorija[10*1024];
int r,w;
static int r_init(void);
static void r_cleanup(void);
module_init(r_init);
module_exit(r_cleanup);
static int r_init(void)
{
    r = 0;
    w= 0;
    printk("<1>Zdravo ninji\n");
    if(register_chrdev(60,"cprimer1",&my_fops)){
    printk("<1>nejke da registrira\n");
    }
    return 0;
}
static void r_cleanup(void)
{
    printk("<1>sajonara\n");
    unregister_chrdev(60,"cprimer1");
    return ;
}

int my_open(struct inode *inode,struct file *filep);
int my_release(struct inode *inode,struct file *filep);
ssize_t my_read(struct file *filep,char *buff,size_t count,loff_t *offp );
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp );
struct file_operations my_fops={
open: my_open,
read: my_read,
write: my_write,
release:my_release,
};
int my_open(struct inode *inode,struct file *filep)
{
    printk("<1> Sega sum vo OPEN\n");
    return 0;
}
int my_release(struct inode *inode,struct file *filep)
{
    printk("<1> Sega sum vo RELEASE\n");
    return 0;
}
ssize_t my_read(struct file *filep,char *buff,size_t count,loff_t *offp )
{
   int rr=count;
   if((5*1024-r)<count)
   {
        copy_to_user(buff,mem+r,count);
   }
   else
   {
    char pom[count];
        d1=5*1024-r;//tolku imame do rkaj da procitame
        d2=count-d1;//kolku kje procitame od pocetok
        strncpy(pom,mem+r,d2);
        strncpy(pom+d1,mem,d1);
        copy_to_user(buff,pom,count);
        r=d2;
   }
   return count;
}
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp )
{
    rr=couunt;
    if((10*1024-w)>count)
    {
        rr=10*1024-w;
        
    }
    else
    {
        char pom[count];
        int d1=10*1024-w;
        int d2=count-d1;
        copy_from_user(buff,pom,count);
        strncpy(mem+w,pom,d1);
        strncpy(mem+5*1024,pom+d1,d2);
        w=5*1024+d2;

    }
    return count;

}
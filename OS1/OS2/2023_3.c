/*Задача 3: 
Да се напише знаковен модул (драјвер) за Linux оперативен систем.
Модулот располага со меморија од 1КВ знаковна меморија, која
иницијално е празна. Запишувањето и читањето од меморијата се прави
од лево на десно, притоа за секои наредни читања/запишувања,
продолжува од каде што има застанато со претходното
читање/запишување, притоа не може да се прочита повеќе од што има
запишано во меморијата. Модулот, во процесот на запишување во
меморијата, дозволува да се запише најмногу 50% од слободната
(преостаната) меморија во модулот. Тоа значи дека доколку (на пример)
во даден момент меморијата е исполнета 512 бајти, најмногу што ќе
дозволи да се запише во драјверот се половина од преостанатите 512
бајти т.е. 256 бајти. Доколку се обиде да се запише повеќе од 50% од
преостаната слободна меморија во модулот, модулот ќе запише само
50% од преостанатата меморија.
*/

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
char memorija[1024];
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
   int p=w-r;
   if(p>=count)
   {
        copy_to_user(buff,mem+r,count);
        r+=count;
        return count;
   }
   else
   {
        copy_to_user(buff,mem+r,p);
        r+=p;
        return p;
   }
}
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp )
{
    int p=(1024-w)/2;
    if(p>=count)
    {
        int z=count;
    }
    else
    {
        z=p; 
        copy_from_user(mem+w,buff,z);
        w+=z;
        return z;
    }
   

}
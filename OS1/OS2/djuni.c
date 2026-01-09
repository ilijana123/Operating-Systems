#include<linux/module.h>
#include<linux/init.h>
#include <linux/fs.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <asm/current.h>
#include <asm/segment.h>
#include <asm/uaccess.h>
#include"zadaca1.h"
MODULE_AUTHOR("flaop");
MODULE_DESCRIPTION("flaop driver");
char memorija[1024];
char key1[8];
char key2[8];
int r,w;
int o1,o2; //gi koristime za da vidime dali memorijata e otklucena so nekoj kluc
static int r_init(void);
static void r_cleanup(void);
module_init(r_init);
module_exit(r_cleanup);
static int r_init(void)
{
    r = 0;
    w= 0;
    o1=0;
    o2=0;
    strcpy(kluc1,"juni123");
    strcpy(kluc2,"juni!@#");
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
    if(o1==1 || o2==1)
    {
        int bytesToRead=w-r>count  ? count:w-r;
        copy_to_user(buff,memorija+r,bytesToRead);
        r+=bytesToRead;
        return bytesToRead;
        if(o1==1){o1=0;}
    }
    else
    {
        return 0;

    }
}
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp ){

    if(o1==1 || o2==1)
    {
        //ako e otklucena so bilo koj kluc
        int bytesToWrite=1024-w>count? count:1024-w;
        copy_from_user(memorija+w,buff,bytesToWrite);
        w+=bytesToWrite;
        if(o1==1){o1=0;}
        return bytesToWrite
    }
    else
    {
        copy_from_user(pomKey,buff,count);
        if(strcmp(pomKey,kluc1)==0)
        {
            o1=1;
        }
        else if(strcmp(pomKey,o2)==0)
        {
            o2=1;
        }

    }
}
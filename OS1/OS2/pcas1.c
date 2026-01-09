/* Да се напише драјвер за дешифрирање на текст. Драјверот работи така што во 
својата меморија чува текст со големина од најмногу 512 бајти. Текстот е иницијално шифриран 
со предефинирана шифра („ssfeit2014“). Дешифрирањето на текстот се прави со запишување на 
шифрата во драјверот. Доколку шифрата што се запишува во драјверот е точна, тогаш на 
следното читање од драјверот, текстот е дешифриран. На секое читање на текстот, најпрво 
истиот мора да биде дешифриран со запишување на шифрата. Шифрирањето на текстот се 
прави со помош на готовата функција void shifriraj(char *shifra, char *tekst, char *shifriran). 
Доколку по дешифрирање на текстот корисникот запише нешто во драјверот, тогаш тоа ќе ја 
пребрише содржината на текстот во драјверот. 
Појаснување:
Дешифрирање на текст:
Запишување на точна шифра во драјверот + читање од драјверот
Менување на содржина на текст:
Запишување на точна шифра во драјверот + запишување во драјверот.*/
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
char memorija[512];
int r,w,status;
char shifra[30];
static int r_init(void);
static void r_cleanup(void);
module_init(r_init);
module_exit(r_cleanup);
static int r_init(void)
{
    r = 0;
    w= 0;
    status=0;
    strcpy(shifra,"osfeit2021");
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
    if(rr>(w-r))
    {
        rr=w-r;
    }
    if(status)
    {
        copy_to_user(buff,mem+r,rr);
        rr+=r;
        status=0;
        return rr;
    }
    else
    {
        char pom[512];
        sifriraj(shifra,mem,pom);
        copy_to_user(buff,pom+r,rr);
        return rr;
    }
}
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp )
{
    if(status)
    {
        int rr=count;
        if((512-w)>count)
        {
            rr=512-w;
        }
        
            copy_from_user(mem+w,buff,rr);
            w+=rr;
            status=0;
            return rr;
        }
    }
    else
    {
        char pom[count];
        copy_from_user(pom,buff,count);
        if(strcmp(pom,sifra)==0)
        {
            status=1;
        }
        return 0;
    }

}
void shifriraj(char *shifra, char *tekst, char *shifriran)
{
    int i;
    int pom;
    int j=strlen(shifra);
    for(i=0; i<strlen(tekst); i++){
    // za strlen potrebno e d) меморија. Кај првиот процес, третиот аргумент е иметоa se vkluci <string.h>
    pom=((int)tekst[i])+((int)shifra[j]);
    if(pom>255) pom=pom-то на процесот (1 или 2). Доколку ID-то е „1“ тогаш тоа е првиот процес, доколку ID-то е „2“255;
    shifriran[i]=pom;
    j-то на процесот (1 или 2). Доколку ID-то е „1“ тогаш тоа е првиот процес, доколку ID-то е „2“-то на процесот (1 или 2). Доколку ID-то е „1“ тогаш тоа е првиот процес, доколку ID-то е „2“;
    if(j<0) j=strlen(shifra);
    }
    shifriran[i]=0;
    return;
}
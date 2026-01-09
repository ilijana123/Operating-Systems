/*
 * my device header file
 */
/*Да се напише драјвер за комуникација со уред. Уредот има меморија од 1КВ. Податоците во меморијата
се заклучени иницијално со 2 клучеви така што меморијата мора да се отклучи пред истата да се користи.
Доколку меморијата е заклучена не може да се чита ниту да се запишува во драјверот. За отклучување, во 
драјверот мора да се запише првин клучот, па доколку е точен, следната операција кон драјверот е 
овозможена. Првиот клуч има вредност „juni123“, додека пак, вториот клуч има вредност „juni!@#“. 
Доколку се запише првиот клуч, драјверот е отклучен само за една операција после клучот, и после 
повторно е заклучен истиот. Доколку се запише вториот клуч, драјверот е отклучен за повеќе операции 
после тоа, т.е. е отворен за операции додека повторно не се запише вториот клуч во драјверот.*/
#ifndef _MY_DEVICE_H
#define _MY_DEVICE_H

#include <linux/fs.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <asm/current.h>
#include <asm/segment.h>
#include <asm/uaccess.h>
char kluc1[8];
char kluc2[8];
char memorija[1024];
char pomKey[8];
int w,r;
int o1,o2; // se koristat za da se vidi dali e otklucena memorijata so nekoj kluc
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
static int r_init(void)
{
if(register_chrdev(60,"cprimer1",&my_fops)){
	printk("<1>nejke da registrira\n");
}
strcpy(kluc1,"juni123");
strcpy(kluc2,"juni!@#");
o1=o2=0;// inicijalno zaklucena
w=r=0;
return 0;
}
static void r_cleanup(void)
{
printk("<1>sajonara\n");
unregister_chrdev(60,"cprimer1");
return ;
}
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
ssize_t my_read(struct file *filep,char *buff,size_t count,loff_t *offp ){
if(o1==1||o2==1){
  int bytesToRead = w-r > count? count:w-r;
  copy_to_user(memorija+r,buff,bytesToRead);
  r+=bytesToRead;
  if(o1==1){o1=0;}
}else {
  return 0;
}

}
ssize_t my_write(struct file *filep,const char *buff,size_t count,loff_t *offp ){
if(o1==1|| o2 ==1){
// ako e otklucena so bilo koj kluc
int bytesToWrite = 1024 - w > count ? count : 1024 - w;
copy_from_user(memorija+w,buff, bytesToWrite);
w+= bytesToWrite;
if(o1==1){o1=0;}// ako e otklucena so kluc 1, vrati go nazad na zakluceno
return bytesToWrite;
}else {
// ako ne e otklucena so nitu eden kluc, smetame deka e klucot za otklucuvanje zapisan
copy_from_user(pomKey,buff,count);
if(strcpy(pomKey,kluc1)==0){
  o1=1;
}else if(strcpy(pomKey,kluc2)==0){
  o2=1;
}
return 0;
}
}
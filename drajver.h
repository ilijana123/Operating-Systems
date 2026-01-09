#ifndef DRAJVER_H
#define DRAJVER_H

#include <linux/fs.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/uaccess.h>

static int mod_init(void);
static void mod_cleanup(void);
int my_open(struct inode *inode, struct file *filep);
int my_release(struct inode *inode, struct file *filep);
ssize_t my_read(struct file *filep, char *buff, size_t count, loff_t *offp);
ssize_t my_write(struct file *filep, const char *buff, size_t count, loff_t *offp);

struct file_operations my_fops = {
	open: my_open,
	read: my_read,
	write: my_write,
	release:my_release,
};

#endif //DRAJVER_H

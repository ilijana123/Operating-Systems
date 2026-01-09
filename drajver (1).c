#include "drajver.h"

#define MEM_SIZE 10000

char memorija[MEM_SIZE];
const char * const memorija_kraj = memorija + MEM_SIZE;
char *sledna_lokacija_zapisuvanje = memorija; //ja sodrzi slednata adresa vo memorijata za zapisuvanje
char *sledna_lokacija_citanje = memorija; //ja sodrzi slednata adresa vo memorijata za citanje
int posledno_zapisano = 0;

MODULE_LICENSE("GPL");
MODULE_AUTHOR("bojan");
MODULE_DESCRIPTION("lab5 zadaca2");

module_init(mod_init);
module_exit(mod_cleanup);

static int mod_init(void) {
    printk(KERN_ALERT "Inicijalizacija na modulot i registracija na uredot\n");
    if(register_chrdev(60,"ured",&my_fops)){
	    printk(KERN_ALERT "Ne moze da se registrira uredot\n");
    }
    return 0;
}

static void mod_cleanup(void) {
    printk(KERN_ALERT "Cistenje i odregistriranje na uredot\n");
    unregister_chrdev(60, "ured");
}

int my_open(struct inode *inode, struct file *filep) {
    printk(KERN_ALERT "Otvoranje na uredot\n");
	return 0;
}

int my_release(struct inode *inode, struct file *filep) {
    printk(KERN_ALERT "Zatvoranje na uredot\n");
	return 0;
}

ssize_t my_read(struct file *filep, char *buff, size_t count, loff_t *offp) {
    if(posledno_zapisano == 0) return -1; //ako nema bajti za citanje, vrati -1
    if(count > posledno_zapisano) count = posledno_zapisano;
    char *nova_lokacija = sledna_lokacija_citanje + count;
    if(nova_lokacija >= memorija_kraj) {
        if (copy_to_user(buff, sledna_lokacija_citanje, memorija_kraj - sledna_lokacija_citanje) != 0) {
	        printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
        }
        if (copy_to_user(buff + (memorija_kraj - sledna_lokacija_citanje), memorija, nova_lokacija - memorija_kraj) != 0) {
	        printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
        }
        sledna_lokacija_citanje = memorija + (nova_lokacija - memorija_kraj);
    } else {
        if (copy_to_user(buff, sledna_lokacija_citanje, count) != 0) {
	        printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
        }
        sledna_lokacija_citanje += count; //pomesti ja posledno pristapenata lokacija
    } 
    posledno_zapisano -= count; //namali go brojot na preostanati bajti za citanje
    return count;

}
ssize_t my_write(struct file *filep, const char *buff, size_t count, loff_t *offp) {
    if(count > MEM_SIZE) return -1; //ako treba da se zapisat povekje od 10 kB, neuspesna e operacijata i vrati -1
    posledno_zapisano = count;
    char *nova_lokacija = sledna_lokacija_zapisuvanje + count;
    if(nova_lokacija >= memorija_kraj) {
        //zapisi prvo do krajot od memorijata
        if (copy_from_user(sledna_lokacija_zapisuvanje, buff, memorija_kraj - sledna_lokacija_zapisuvanje) != 0) {
		    printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
		}
		//sega prodolzi so zapisuvanje od pocetok na memorijata
		if (copy_from_user(memorija, buff + (memorija_kraj - sledna_lokacija_zapisuvanje), nova_lokacija - memorija_kraj) != 0) {
		    printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
		}
		sledna_lokacija_zapisuvanje = memorija + (nova_lokacija - memorija_kraj);
    } else {
        if (copy_from_user(sledna_lokacija_zapisuvanje, buff, nova_lokacija - sledna_lokacija_zapisuvanje) != 0) {
		    printk(KERN_ALERT "Kopiranjeto kernel -> userspace ne bese uspesno.\n");
		}
		sledna_lokacija_zapisuvanje = nova_lokacija;
    }
    
    return count;
}

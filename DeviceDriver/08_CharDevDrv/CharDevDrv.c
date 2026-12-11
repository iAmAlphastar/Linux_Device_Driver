//Header files

#include<linux/init.h>
#include<linux/module.h>
#include<linux/version.h>
#include<linux/kernel.h>
#include<linux/types.h>
#include<linux/kdev_t.h>
#include<linux/fs.h>
#include<linux/device.h>
#include<linux/cdev.h>
#include<asm/uaccess.h>
#include<linux/sched.h>

//global variable declarations
static dev_t first;
static struct cdev my_char_dev;
static struct class *my_device_class_ptr;
#define MAXLEN 4000	//corresponds to 4K memeory page size
static char mybuffer[MAXLEN];

//global function declarations
static int rs_open(struct inode *inode_ptr,struct file *file_ptr)
{
	//code
	printk(KERN_INFO "RS Driver's open(): PID of process using this device is %d\n",current->pid);
	return(0);
}

static int rs_close(struct inode *inode_ptr, struct file *file_ptr)
{
	//code
	printk(KERN_INFO "RS Driver close()\n");
	return(0);
}

static ssize_t rs_read(struct file *file_ptr, char __user *buffer, size_t length, loff_t *offset)
{
	printk(KERN_INFO "RS Read()..\n"); 

	return(0);
}

static ssize_t rs_write(struct file *file_ptr, const char __user *buffer,size_t length,loff_t *offset)
{
	printk(KERN_INFO "RS Write()..\n");
	return(0);
}

static loff_t rs_lseek(struct file *file_ptr,loff_t offset, int origin)
{
	printk(KERN_INFO "RS lseek..\n");

	return(0);
}

//global structure/union/typedef/enum declarations
static struct file_operations rs_fops={.owner=THIS_MODULE,
					.open=rs_open,
					.release=rs_close,
					.read=rs_read,
					.write=rs_write,
					.llseek=rs_lseek};

static int __init rs_init(void)
{
	//code
	int major=250;	//hardcode 250 may vary dynamically from system to system and hence we may get 251
	int minor=0;	//hard code
	
	first=MKDEV(major,minor);
	
	if(alloc_chrdev_region(&first,0,1,"RS")<0)
		return(-1);

	if((my_device_class_ptr=class_create(THIS_MODULE,"rs_chardev_class"))==NULL)
	{
		unregister_chrdev_region(first,1);
		return(-1);
	}
	
	//for linux kernel > 2.6.26 : device_create(my_device_class_ptr,NULL,first,NULL,"rs_chardev")
	//if used for linux kernel < 2.6.26, "warning : too mant arguments for format" occurs
	
	if(device_create(my_device_class_ptr,NULL,first,NULL,"rs_chardev")==NULL)
	{
		class_destroy(my_device_class_ptr);
		unregister_chrdev_region(first,1);
		return(-1);	
	}

	cdev_init(&my_char_dev,&rs_fops);
	if(cdev_add(&my_char_dev,first,1)==-1)
	{
		device_destroy(my_device_class_ptr,first);
		class_destroy(my_device_class_ptr);
		unregister_chrdev_region(first,1);
		return(-1);
	}

	printk(KERN_INFO "Welcome rs : Linux Char DEvice Driver Is successfully Registered.\n");

	return(0);

}

static void __exit rs_exit(void)
{
	//code
	
	cdev_del(&my_char_dev);
	device_destroy(my_device_class_ptr,first);
	class_destroy(my_device_class_ptr);
	unregister_chrdev_region(first,1);
	printk(KERN_INFO "GoodBye By RS : Linux Character Device Driver is Successfully unregistered.\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("rs : Linux Character Driver");


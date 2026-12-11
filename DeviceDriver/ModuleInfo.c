#include<linux/init.h>
#include<linux/module.h>


static int __init rs_init(void)
{
	printk(KERN_INFO "Hello World ... !\n");
	return(0);
}

static void __exit rs_exit(void)
{
	printk(KERN_INFO "Exitting from module..!\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : First Linux Kernel Module");
MODULE_VERSION("1.0");


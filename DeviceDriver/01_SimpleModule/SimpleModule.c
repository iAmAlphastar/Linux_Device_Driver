#include<linux/init.h>
#include<linux/module.h>

static int rs_init(void)
{
	printk(KERN_INFO "Hello, World RPI4B...!\n");
	return(0);
}

static void rs_exit(void)
{
	printk(KERN_INFO "Exitting Kernel Module\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD / GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : First Kernel Module\n");


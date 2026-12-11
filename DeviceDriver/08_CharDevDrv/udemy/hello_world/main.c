#include <linux/module.h>
#include <linux/init.h>

static int __init rs_init(void)
{
	printk(KERN_INFO "Hello, World\n");	
	return(0);
}

static void __exit rs_exit(void)
{
	printk(KERN_INFO "Goodbye World\n");
}

//register your init & exit functions

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("a simple kernel module hello world");
MODULE_INFO(board, "Raspberry Pi 4b+");

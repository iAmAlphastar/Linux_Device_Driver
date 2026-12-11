#include<linux/init.h>
#include<linux/module.h>
#include"Export.h"

int num;

static int __init rs_init(void)
{
	//code
	num = 1300;
	printk(KERN_INFO "This module is with multiple export symbols...\n");
	return(0);
}

static void __exit rs_exit(void)
{
	//code
	printk(KERN_INFO "Exitting from module with multiple export symbols..\n");
}

void exportedFunction(void)
{
	//code
	printk(KERN_INFO "I Am An Exported Function from module Export.ko\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : Module with multiple export symbols");

EXPORT_SYMBOL(exportedFunction);
EXPORT_SYMBOL(num);

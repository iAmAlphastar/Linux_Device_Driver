#include<linux/init.h>
#include<linux/module.h>
#include"Export.h"

static int __init rs_init(void)
{
	//code
	exportedFunction();
	printk(KERN_INFO "Imported Symbol 'num' = %d from export.ko\n",num);
	printk(KERN_INFO "This is the module which is using export symbols..\n");
	return(0);
}

static void __exit rs_exit(void)
{
	//code
	printk(KERN_INFO "Exitting from Module which is using Exported Symbols..\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : Module using exported symbols");


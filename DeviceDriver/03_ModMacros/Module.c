#include<linux/init.h>
#include<linux/module.h>

static int __init rs_init(void)
{
	//code
	printk(KERN_INFO "This is the module with Marcos...\n");
	return(0);
}

static void __exit rs_exit(void)
{
	printk(KERN_INFO "Exitting From the Module..\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : Module with Macro");

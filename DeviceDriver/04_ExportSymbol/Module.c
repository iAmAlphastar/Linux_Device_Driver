#include<linux/init.h>
#include<linux/module.h>

int num=100;
EXPORT_SYMBOL(num);

static int __init rs_init(void)
{
	//code
	printk(KERN_INFO "This Module is with one export symbol...\n");
	return(0);
}

static void __exit rs_exit(void)
{
	//code
	printk(KERN_INFO "Exitting From Module With one export symbol...\n");
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : Export Symbol module");

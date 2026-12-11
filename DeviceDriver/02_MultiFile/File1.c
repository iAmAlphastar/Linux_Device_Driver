#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : Two file Kernel Module...\n");

static int rs_init(void)
{
	//code
	printk(KERN_INFO "This is first file of two file Module..\n");
	return(0);
}

module_init(rs_init);

#include<linux/init.h>
#include<linux/module.h>

static void rs_exit(void)
{
	//code
	printk(KERN_INFO "Exitting from two file module..\n");
}

module_exit(rs_exit);


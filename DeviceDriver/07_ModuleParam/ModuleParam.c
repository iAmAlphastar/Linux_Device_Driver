#include<linux/init.h>
#include<linux/module.h>
#include<linux/moduleparam.h>

static char *toWhom="World";
static int howManyTimes=1;

module_param(toWhom,charp,S_IRUGO);
module_param(howManyTimes,int,S_IRUGO);

static int rs_init(void)
{
	//code
	int i;
	printk(KERN_INFO "Inside rs_init()\n");
		
	for(i = 0;i < howManyTimes; i++)
		printk(KERN_INFO "Hello %s !!!\n",toWhom);
	return(0);
}

static void rs_exit(void)
{
	int i;
	
	for(i = 0; i < howManyTimes; i++)
		printk(KERN_INFO "Exiting Goodbye %s !!!\n",toWhom);
}

module_init(rs_init);
module_exit(rs_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("alphastar");
MODULE_DESCRIPTION("RS : First Linux Kernel Module");
	

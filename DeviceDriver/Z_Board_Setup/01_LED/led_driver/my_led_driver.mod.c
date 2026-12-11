#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/elfnote-lto.h>
#include <linux/export-internal.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;
BUILD_LTO_INFO;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif


static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x5c743c23, "__platform_driver_register" },
	{ 0x60178123, "sysfs_remove_groups" },
	{ 0x16117b36, "gpiod_set_value" },
	{ 0x20cf1d7c, "_dev_info" },
	{ 0x124bad4d, "kstrtobool" },
	{ 0x8da6585d, "__stack_chk_fail" },
	{ 0xe783e261, "sysfs_emit" },
	{ 0x430a0a3a, "devm_kmalloc" },
	{ 0xe914b571, "devm_gpiod_get" },
	{ 0xfbc2711f, "sysfs_create_groups" },
	{ 0x5c0342c9, "_dev_err" },
	{ 0xb5eefcfc, "platform_driver_unregister" },
	{ 0x2d28d689, "module_layout" },
};

MODULE_INFO(depends, "");

MODULE_ALIAS("of:N*T*Ccustom,gpio-led");
MODULE_ALIAS("of:N*T*Ccustom,gpio-ledC*");

MODULE_INFO(srcversion, "960A9BB0C70E9989E21A915");

#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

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



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x92997ed8, "_printk" },
	{ 0xe2964344, "__wake_up" },
	{ 0x4f7e0494, "gpiod_put" },
	{ 0xb2efb286, "gpiod_get_index" },
	{ 0x45696576, "_dev_err" },
	{ 0xcfcce16f, "platform_driver_unregister" },
	{ 0x3732f766, "device_destroy" },
	{ 0xec3a392c, "class_destroy" },
	{ 0xb88a2432, "cdev_del" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x4b0d7841, "gpiod_to_irq" },
	{ 0xc1514a3b, "free_irq" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0x7636e2b6, "cdev_init" },
	{ 0xc77ea9f2, "cdev_add" },
	{ 0xb2d13c2b, "class_create" },
	{ 0x0c795224, "device_create" },
	{ 0x5353a139, "__platform_driver_register" },
	{ 0x92d5838e, "request_threaded_irq" },
	{ 0x97f01b96, "gpiod_get_value" },
	{ 0x656e4a6e, "snprintf" },
	{ 0x6cbbfc54, "__arch_copy_to_user" },
	{ 0xfe487975, "init_wait_entry" },
	{ 0x01000e51, "schedule" },
	{ 0x8c26d495, "prepare_to_wait_event" },
	{ 0x92540fbf, "finish_wait" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0xdcb764ad, "memset" },
	{ 0x8c8569cb, "kstrtoint" },
	{ 0x12a4e128, "__arch_copy_from_user" },
	{ 0x61eb329b, "gpiod_set_value" },
	{ 0x38022ea8, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "474E66AA0E94F04180993ED");

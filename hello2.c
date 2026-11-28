// SPDX-License-Identifier: GPL-2.0
/*
 * hello2 - prints the greeting "hello_count" times via print_hello()
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/bug.h>
#include "hello1.h"

MODULE_AUTHOR("Nazar");
MODULE_DESCRIPTION("Lab 6: hello2, uses print_hello() from hello1");
MODULE_LICENSE("GPL");

static unsigned int count = 1;
module_param_named(hello_count, count, uint, 0444);
MODULE_PARM_DESC(hello_count, "Greetings to print (default 1, max 10)");

static int __init hello2_init(void)
{
	unsigned int i;
	int err;

	BUG_ON(count > 10);

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello2: unusual count %u\n", count);

	for (i = 0; i < count; i++) {
		err = print_hello();
		if (err) {
			pr_err("hello2: print_hello() failed: %d\n", err);
			return err;
		}
	}
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);

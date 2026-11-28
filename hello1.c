// SPDX-License-Identifier: GPL-2.0
/*
 * hello1 - keeps the list of greetings and exports print_hello()
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_AUTHOR("Nazar");
MODULE_DESCRIPTION("Lab 6: hello1, list of greetings + print_hello()");
MODULE_LICENSE("GPL");

struct hello_item {
	struct list_head node;
	ktime_t before;
	ktime_t after;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	static unsigned int call_no;
	struct hello_item *item;

	item = kmalloc(sizeof(*item), GFP_KERNEL);
	/* fault injection: pretend kmalloc() returned 0 on the 5th call */
	if (++call_no == 5) {
		kfree(item);
		item = NULL;
	}

	item->before = ktime_get();
	pr_info("Hello, world!\n");
	item->after = ktime_get();

	list_add_tail(&item->node, &hello_list);
	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_item *item, *tmp;

	list_for_each_entry_safe(item, tmp, &hello_list, node) {
		pr_info("hello1: print took %lld ns\n",
			ktime_to_ns(ktime_sub(item->after, item->before)));
		list_del(&item->node);
		kfree(item);
	}
	pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);

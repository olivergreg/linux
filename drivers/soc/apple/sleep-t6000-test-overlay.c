// SPDX-License-Identifier: GPL-2.0-only OR MIT
/*
 * TEST ONLY, not for submission: applies sleep-t6000-test-overlay.dtso to a
 * J314s device tree that has no sleep controller, before the drivers that
 * read the added properties probe.
 */
#include <linux/init.h>
#include <linux/of.h>
#include <linux/printk.h>

extern u8 __dtbo_sleep_t6000_test_overlay_begin[];
extern u8 __dtbo_sleep_t6000_test_overlay_end[];

static int __init t6000_sleep_test_overlay_init(void)
{
	struct device_node *np;
	int ovcs_id, ret;

	if (!of_machine_is_compatible("apple,j314s"))
		return 0;
	np = of_find_compatible_node(NULL, NULL, "apple,t6000-sleep");
	if (np) {
		of_node_put(np);
		return 0;
	}
	ret = of_overlay_fdt_apply(__dtbo_sleep_t6000_test_overlay_begin,
				   __dtbo_sleep_t6000_test_overlay_end -
				   __dtbo_sleep_t6000_test_overlay_begin,
				   &ovcs_id, NULL);
	pr_info("apple-sleep: test overlay for the J314s sleep nodes: %d\n", ret);
	return 0;
}
subsys_initcall(t6000_sleep_test_overlay_init);

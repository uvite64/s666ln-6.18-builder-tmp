// SPDX-License-Identifier: GPL-2.0
#include "omnivision_tcm_core.h"
#include "omnivision_transsion.h"

extern struct ovt_tcm_hcd *g_tcm_hcd;
extern int ovt_tcm_suspend(struct device *dev);
extern int ovt_tcm_resume(struct device *dev);
extern int ovt_tcm_module_init(void);
extern void ovt_tcm_module_exit(void);

static int tran_ovt_ts_init(void)
{
	tran_func_in();
	ovt_tcm_module_init();
	tran_func_out();
	return 0;
}

static void tran_ovt_suspend(struct device *h)
{
	struct ovt_tcm_hcd *tcm_hcd = g_tcm_hcd;

	if (tcm_hcd && tcm_hcd->pdev)
		ovt_tcm_suspend(&tcm_hcd->pdev->dev);
}

static void tran_ovt_resume(struct device *h)
{
	struct ovt_tcm_hcd *tcm_hcd = g_tcm_hcd;

	if (tcm_hcd && tcm_hcd->pdev)
		ovt_tcm_resume(&tcm_hcd->pdev->dev);
}

static const char *support_list[] = {
	"td4160",
	NULL,
};

static struct tran_ts_controller_ops controller_ops = {
	.init = tran_ovt_ts_init,
	.suspend = tran_ovt_suspend,
	.resume = tran_ovt_resume,
};

static struct tran_ts_controller_ext_ops controller_ext_ops = {
	.tp_reset_level = NULL,
	.resume_by_ddi = NULL,
};

struct tran_ts_controller ovt_controller = {
	.ic_name = NULL,
	.vendor = "omnivision",
	.gesture_maps = NULL,
	.selftest_data = NULL,
	.support_list = support_list,
	.input_dev = NULL,
	.ops = &controller_ops,
	.ext_ops = &controller_ext_ops,
	.ts = NULL,
};

static int __init controller_module_init(void)
{
	register_ts_controller(&ovt_controller);
	return 0;
}

static void __exit controller_module_exit(void)
{
	unregister_ts_controller(&ovt_controller);
	ovt_tcm_module_exit();
}

module_init(controller_module_init);
module_exit(controller_module_exit);

MODULE_AUTHOR("Transsion TP Driver Team");
MODULE_DESCRIPTION("Transsion OmniVision TD4160 Touchscreen Driver");
MODULE_LICENSE("GPL v2");

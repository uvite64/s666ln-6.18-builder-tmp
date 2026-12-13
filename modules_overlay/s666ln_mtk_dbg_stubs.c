// SPDX-License-Identifier: GPL-2.0
/*
 * Minimal stubs for optional MediaTek debug/profiling/DP/GPUEB/MML hooks
 * so core MT6789 6.18 recovery modules (DRM/IOMMU/CMDQ/TCPC) link cleanly
 * without pulling in out-of-scope telemetry, GPU, or MML modules.
 */
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/types.h>
#include <linux/mm.h>
#include <drm/drm_gem.h>

const struct vm_operations_struct drm_gem_dma_vm_ops = {
	.open = drm_gem_vm_open,
	.close = drm_gem_vm_close,
};
EXPORT_SYMBOL_GPL(drm_gem_dma_vm_ops);

/* SMI / IOMMU optional debug hooks */
s32 mtk_smi_dbg_hang_detect(char *user) { return 0; }
EXPORT_SYMBOL_GPL(mtk_smi_dbg_hang_detect);

void mtk_smi_dbg_dump_for_disp(void) {}
EXPORT_SYMBOL_GPL(mtk_smi_dbg_dump_for_disp);

int mtk_smi_dbg_register_notifier(struct notifier_block *nb) { return 0; }
EXPORT_SYMBOL_GPL(mtk_smi_dbg_register_notifier);

int mtk_smi_dbg_unregister_notifier(struct notifier_block *nb) { return 0; }
EXPORT_SYMBOL_GPL(mtk_smi_dbg_unregister_notifier);

void mt_irq_dump_status(unsigned int irq) {}
EXPORT_SYMBOL_GPL(mt_irq_dump_status);

int mtk_iommu_register_fault_callback(int port, void *fn, void *cb_data, bool is_vpu) { return 0; }
EXPORT_SYMBOL_GPL(mtk_iommu_register_fault_callback);

/* MT6789 has no DisplayPort hardware; stub unused mtk_dp.o symbols */
ssize_t drm_dp_dpcd_read(void *aux, unsigned int offset, void *buffer, size_t size) { return -ENODEV; }
EXPORT_SYMBOL_GPL(drm_dp_dpcd_read);
ssize_t drm_dp_dpcd_write(void *aux, unsigned int offset, void *buffer, size_t size) { return -ENODEV; }
EXPORT_SYMBOL_GPL(drm_dp_dpcd_write);
void drm_dp_link_train_clock_recovery_delay(void *aux, const u8 *dpcd) {}
EXPORT_SYMBOL_GPL(drm_dp_link_train_clock_recovery_delay);
bool drm_dp_clock_recovery_ok(const u8 *link_status, int lane_count) { return false; }
EXPORT_SYMBOL_GPL(drm_dp_clock_recovery_ok);
void drm_dp_link_train_channel_eq_delay(void *aux, const u8 *dpcd) {}
EXPORT_SYMBOL_GPL(drm_dp_link_train_channel_eq_delay);
bool drm_dp_channel_eq_ok(const u8 *link_status, int lane_count) { return false; }
EXPORT_SYMBOL_GPL(drm_dp_channel_eq_ok);
void drm_dp_aux_init(void *aux) {}
EXPORT_SYMBOL_GPL(drm_dp_aux_init);
int drm_dp_aux_register(void *aux) { return -ENODEV; }
EXPORT_SYMBOL_GPL(drm_dp_aux_register);

/* Optional AEE / GPIO / Devinfo / TCPC / SLBC / MML hooks */
int aee_get_mode(void) { return 0; }
EXPORT_SYMBOL_GPL(aee_get_mode);
void aee_kernel_RT_Monitor_api_factory(void) {}
EXPORT_SYMBOL(aee_kernel_RT_Monitor_api_factory);
void gpio_dump_regs_range(int start, int end) {}
EXPORT_SYMBOL_GPL(gpio_dump_regs_range);
u32 get_devinfo_with_index(u32 index) { return 0; }
EXPORT_SYMBOL_GPL(get_devinfo_with_index);
int tcpci_set_water_protection(void *tcpc, bool en) { return 0; }
EXPORT_SYMBOL(tcpci_set_water_protection);
int moto_chg_tcmd_register(void *client) { return 0; }
EXPORT_SYMBOL(moto_chg_tcmd_register);
void mml_pq_util_aee(const char *fmt, ...) {}
EXPORT_SYMBOL_GPL(mml_pq_util_aee);
int slbc_disable_dcc(bool disable) { return 0; }
EXPORT_SYMBOL_GPL(slbc_disable_dcc);
void mrdump_mini_add_extra_file(unsigned long vaddr, unsigned long paddr,
				unsigned long size, const char *name) {}
EXPORT_SYMBOL(mrdump_mini_add_extra_file);
int mtk_set_pf_ctrl_enable(bool enable, unsigned int user) { return 0; }
EXPORT_SYMBOL_GPL(mtk_set_pf_ctrl_enable);
int mtk_get_pf_ctrl_enable(void) { return 0; }
EXPORT_SYMBOL_GPL(mtk_get_pf_ctrl_enable);
int mtk_smi_dbg_register_pwr_ctrl_cb(void *cb) { return 0; }
EXPORT_SYMBOL_GPL(mtk_smi_dbg_register_pwr_ctrl_cb);
int mtk_smi_dbg_unregister_pwr_ctrl_cb(void *cb) { return 0; }
EXPORT_SYMBOL_GPL(mtk_smi_dbg_unregister_pwr_ctrl_cb);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("itel RS4 (S666LN) MT6789 6.18 minimal recovery debug/hook stubs");

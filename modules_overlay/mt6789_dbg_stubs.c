// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/types.h>
#include <linux/mm.h>
#include <drm/drm_gem.h>

struct platform_device;
struct seq_file;

const struct vm_operations_struct drm_gem_dma_vm_ops = {
	.open = drm_gem_vm_open,
	.close = drm_gem_vm_close,
};
EXPORT_SYMBOL_GPL(drm_gem_dma_vm_ops);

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

u32 get_min_freq_from_axi_mon(u32 mux_id) { return 0; }
EXPORT_SYMBOL_GPL(get_min_freq_from_axi_mon);

void *get_mux_axi_pair_by_comm_port(u32 comm_id, u32 port_id) { return NULL; }
EXPORT_SYMBOL_GPL(get_mux_axi_pair_by_comm_port);

void *get_mux_axi_pair_by_larb(u32 larb_id) { return NULL; }
EXPORT_SYMBOL_GPL(get_mux_axi_pair_by_larb);

int mtk_mmdvfs_debug_release_step0(void) { return 0; }
EXPORT_SYMBOL_GPL(mtk_mmdvfs_debug_release_step0);

void mtk_mmmc_enable_axi_limiter(u32 hwid, u32 axi_mon_state) {}
EXPORT_SYMBOL_GPL(mtk_mmmc_enable_axi_limiter);

void mtk_mmmc_set_bw_limiter(u32 hwid, u32 r_bw, u32 w_bw, u32 min_freq) {}
EXPORT_SYMBOL_GPL(mtk_mmmc_set_bw_limiter);

void mtk_mmmc_set_ostdbl(u32 hwid, u32 min_freq) {}
EXPORT_SYMBOL_GPL(mtk_mmmc_set_ostdbl);

void mtk_mmmc_set_ostdbl_by_larb(u32 hwid, u32 r_bw, u32 v2_avg_w_bw, u32 min_freq) {}
EXPORT_SYMBOL_GPL(mtk_mmmc_set_ostdbl_by_larb);

u32 mtk_set_mmmc_rg(u32 hw, u32 id, u32 offset, u32 value, u32 mask) { return 0; }
EXPORT_SYMBOL_GPL(mtk_set_mmmc_rg);

int _gate_ic_backlight_set(unsigned int brightness) { return 0; }
EXPORT_SYMBOL_GPL(_gate_ic_backlight_set);

int mtk_drm_gateic_set_backlight(unsigned int level, char func) { return 0; }
EXPORT_SYMBOL_GPL(mtk_drm_gateic_set_backlight);

int mmdvfs_debug_status_dump(struct seq_file *file) { return 0; }
EXPORT_SYMBOL_GPL(mmdvfs_debug_status_dump);

int mmdvfs_stop_record(void) { return 0; }
EXPORT_SYMBOL_GPL(mmdvfs_stop_record);

/* MT6789 uses LPDDR4X; mmqos-mt6789 only populates .hrt_LPDDR4 (TYPE_LPDDR4X == 6) */
unsigned int mtk_dramc_get_ddr_type(void) { return 6; }
EXPORT_SYMBOL_GPL(mtk_dramc_get_ddr_type);

void mtk_emiisu_record_off(void) {}
EXPORT_SYMBOL_GPL(mtk_emiisu_record_off);

struct platform_device *mml_get_plat_device(struct platform_device *pdev) { return NULL; }
EXPORT_SYMBOL_GPL(mml_get_plat_device);

void *mml_drm_get_context(struct platform_device *pdev, void *disp, void *dctx) { return NULL; }
EXPORT_SYMBOL_GPL(mml_drm_get_context);

void mml_drm_put_context(void *dctx) {}
EXPORT_SYMBOL_GPL(mml_drm_put_context);

bool mml_drm_query_hw_support(const void *info) { return false; }
EXPORT_SYMBOL_GPL(mml_drm_query_hw_support);

/* MML_MODE_NOT_SUPPORT == -1 */
int mml_drm_query_cap(void *dctx, void *info) { return -1; }
EXPORT_SYMBOL_GPL(mml_drm_query_cap);

u32 mml_drm_get_hw_caps(void *dctx) { return 0; }
EXPORT_SYMBOL_GPL(mml_drm_get_hw_caps);

int mml_drm_query_multi_layer(void *dctx, void *infos, u32 cnt, u32 duration_us) { return 0; }
EXPORT_SYMBOL_GPL(mml_drm_query_multi_layer);

bool mml_drm_ctx_idle(void *dctx) { return true; }
EXPORT_SYMBOL_GPL(mml_drm_ctx_idle);

s32 mml_drm_submit(void *dctx, void *submit, void *cb_param) { return -ENODEV; }
EXPORT_SYMBOL_GPL(mml_drm_submit);

void mml_drm_submit_timeout(void) {}
EXPORT_SYMBOL_GPL(mml_drm_submit_timeout);

s32 mml_drm_stop(void *dctx, void *submit, bool force) { return 0; }
EXPORT_SYMBOL_GPL(mml_drm_stop);

void mml_drm_kick_done(void *dctx) {}
EXPORT_SYMBOL_GPL(mml_drm_kick_done);

s32 mml_drm_racing_config_sync(void *dctx, void *pkt, u32 disp_fid) { return 0; }
EXPORT_SYMBOL_GPL(mml_drm_racing_config_sync);

s32 mml_drm_racing_stop_sync(void *dctx, void *pkt) { return 0; }
EXPORT_SYMBOL_GPL(mml_drm_racing_stop_sync);

void mml_drm_set_panel_pixel(void *dctx, u32 panel_width, u32 panel_height) {}
EXPORT_SYMBOL_GPL(mml_drm_set_panel_pixel);

void mml_drm_split_info(void *submit, void *submit_pq) {}
EXPORT_SYMBOL_GPL(mml_drm_split_info);

void mml_dbgtp_register(const void *funcs) {}
EXPORT_SYMBOL_GPL(mml_dbgtp_register);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("MT6789 optional debug and hook stubs");

// SPDX-License-Identifier: GPL-2.0
/*
 * FocalTech FT8057S DPT/CTC HD+ 720x1612 120Hz DSI VDO panel driver (itel RS4 S666LN)
 * Hardware timings, bias voltages (+6.0V/-6.0V), GPIOs, backlight encoding,
 * and DSI init sequences verified from stock itel RS4 (S666LN) panel binary.
 */

#include <drm/drm_device.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <linux/backlight.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/of_graph.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>

#include "mtk_panel_ext.h"
#include "tran_drm_panel_i2c.h"

struct lcm {
	struct device *dev;
	struct drm_panel panel;
	struct backlight_device *backlight;
	struct gpio_desc *reset_gpio;
	struct gpio_desc *bias_pos;
	struct gpio_desc *bias_neg;
	bool prepared;
	bool enabled;
	int error;
};

static char bl_tb0[] = { 0x51, 0xff, 0x0f };

static inline struct lcm *panel_to_lcm(struct drm_panel *panel)
{
	return container_of(panel, struct lcm, panel);
}

static void lcm_dcs_write(struct lcm *ctx, const void *data, size_t len)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(ctx->dev);
	ssize_t ret;

	if (ctx->error < 0)
		return;

	ret = mipi_dsi_dcs_write_buffer(dsi, data, len);
	if (ret < 0) {
		dev_err(ctx->dev, "error %zd writing seq: %ph\n", ret, data);
		ctx->error = ret;
	}
}

#define lcm_dcs_write_seq_static(ctx, seq...) \
	({ \
		static const u8 d[] = { seq }; \
		lcm_dcs_write(ctx, d, ARRAY_SIZE(d)); \
	})

static void lcm_panel_init(struct lcm *ctx)
{
	ctx->reset_gpio = devm_gpiod_get(ctx->dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio)) {
		dev_err(ctx->dev, "cannot get reset_gpio %ld\n", PTR_ERR(ctx->reset_gpio));
		return;
	}
	gpiod_set_value(ctx->reset_gpio, 1);
	usleep_range(5000, 6000);
	gpiod_set_value(ctx->reset_gpio, 0);
	usleep_range(3000, 4000);
	gpiod_set_value(ctx->reset_gpio, 1);
	usleep_range(10000, 12000);
	devm_gpiod_put(ctx->dev, ctx->reset_gpio);

	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0xff, 0x80, 0x57, 0x01);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xff, 0x80, 0x57);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x2a, 0x00, 0x00, 0x02, 0xcf);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x2b, 0x00, 0x00, 0x06, 0x4b);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa3);
	lcm_dcs_write_seq_static(ctx, 0xb3, 0x06, 0x4c, 0x00, 0x18);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x93);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x75);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x97);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x75);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x9a);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x41);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x9c);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x41);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb6);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x61, 0x61);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb8);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x37, 0x37);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0xd8, 0x33, 0x33);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x82);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x55);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x83);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x07);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x96);
	lcm_dcs_write_seq_static(ctx, 0xf5, 0x0d);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x86);
	lcm_dcs_write_seq_static(ctx, 0xf5, 0x0d);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x94);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x25);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x9b);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x51);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa3);
	lcm_dcs_write_seq_static(ctx, 0xa5, 0x04);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x99);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x56);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x86);
	lcm_dcs_write_seq_static(ctx, 0xb7, 0x80);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa5);
	lcm_dcs_write_seq_static(ctx, 0xb0, 0x1d);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x00, 0xd2, 0x00, 0x2e, 0x00, 0x1c);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x00, 0x7f, 0x00, 0x2e, 0x00, 0x1c);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x00, 0xd2, 0x00, 0x2e, 0x00, 0x1c);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x01, 0x0f, 0x00, 0x2e, 0x1c);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc1);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x01, 0x33, 0x01, 0x0a, 0x00, 0xcd, 0x01, 0x8f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x70);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x00, 0x7f, 0x00, 0x2e, 0x00, 0x1c);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa3);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x00, 0x33, 0x00, 0x3c, 0x00, 0x02);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb7);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x00, 0x33);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x73);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x09, 0x09);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x01, 0x81, 0x09, 0x09, 0x00, 0x78, 0x00, 0x96, 0x00, 0x78, 0x00, 0x96, 0x00, 0x78, 0x00, 0x96);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x00, 0xa5, 0x16, 0x8f, 0x00, 0xa5, 0x80, 0x09, 0x09, 0x00, 0x07, 0xd0, 0x16, 0x16, 0x17);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x20, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x87, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xd1);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe1);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x08, 0x03, 0xc3, 0x03, 0xc3, 0x02, 0xb0, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf1);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x14, 0x14, 0x1e, 0x01, 0x52, 0x01, 0x52, 0x01, 0x53);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x00, 0x00, 0x6d, 0x71);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb5);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x03, 0x03, 0x5b, 0x5f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc0);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x06, 0x06, 0x47, 0x4b);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc5);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x06, 0x06, 0x4b, 0x4f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x60);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x00, 0x00, 0x6d, 0x71, 0x03, 0x03, 0x5b, 0x5f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x70);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x00, 0x00, 0x65, 0x69, 0x03, 0x03, 0x53, 0x57);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xaa);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x80, 0x80, 0x1c, 0x18);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xd1);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x03, 0xaa, 0x05, 0x22, 0x09, 0x59, 0x05, 0x87, 0x08, 0x23, 0x0f, 0xac);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe1);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x05, 0x22);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe2);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x06, 0xde, 0x06, 0xdd, 0x06, 0xdd, 0x06, 0xdd, 0x06, 0xdd, 0x06, 0xdd);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x01);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf5);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf6);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x78);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf1);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x78);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf7);
	lcm_dcs_write_seq_static(ctx, 0xcf, 0x11);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x1f, 0x78, 0x78);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xd1);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x00, 0x0a, 0x01, 0x01, 0x01, 0x50, 0x01);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe8);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x01, 0x50, 0x01, 0x50);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xcc, 0x26, 0x1c, 0x26, 0x26, 0x26, 0x1d, 0x01, 0x00, 0x00, 0x07, 0x09, 0x0b, 0x0d, 0x0f, 0x11, 0x03);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xcc, 0x05, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xcd, 0x26, 0x1c, 0x26, 0x26, 0x26, 0x1d, 0x01, 0x00, 0x00, 0x06, 0x08, 0x0a, 0x0c, 0x0e, 0x10, 0x02);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xcd, 0x04, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xcc, 0x26, 0x26, 0x1c, 0x26, 0x26, 0x1d, 0x01, 0x00, 0x00, 0x08, 0x06, 0x10, 0x0e, 0x0c, 0x0a, 0x04);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xcc, 0x02, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xcd, 0x26, 0x26, 0x1c, 0x26, 0x26, 0x1d, 0x01, 0x00, 0x00, 0x09, 0x07, 0x11, 0x0f, 0x0d, 0x0b, 0x05);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xcd, 0x03, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xed);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0xc1);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xee);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xc3, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x55, 0x55, 0x55, 0x55);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc0);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x55, 0x55, 0x55, 0x55);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xd2);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x83, 0x00, 0x83, 0x83, 0x00, 0x83, 0x83, 0x00, 0x83, 0x83, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe0);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x83, 0x83, 0x00, 0x83, 0x83, 0x00, 0x83, 0x83, 0x00, 0x83, 0x83, 0x00, 0x83);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xfa);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x83, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xef);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x68);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x90, 0x05, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x6c);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x8f, 0x05, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x70);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x8e, 0x05, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x74);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x8d, 0x05, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xea);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x12, 0x00, 0x11, 0x07, 0x20, 0x8c, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x8c);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x8a, 0x04, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x91);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x89, 0x05, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x96);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x88, 0x06, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x9b);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x87, 0x07, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa0);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x86, 0x00, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa5);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x85, 0x00, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xaa);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x84, 0x00, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xaf);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x83, 0x00, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb4);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x82, 0x01, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb9);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x81, 0x02, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xbe);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x80, 0x03, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc3);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0x01, 0x04, 0x15, 0x9a, 0x9f);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xdc);
	lcm_dcs_write_seq_static(ctx, 0xc2, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0xbb, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe8);
	lcm_dcs_write_seq_static(ctx, 0xc3, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xec);
	lcm_dcs_write_seq_static(ctx, 0xc3, 0x00, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf9);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x20);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xfe);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x08);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xf8);
	lcm_dcs_write_seq_static(ctx, 0xcd, 0x8c, 0x55, 0x8b);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xfc);
	lcm_dcs_write_seq_static(ctx, 0xcb, 0x08, 0x40);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xfb);
	lcm_dcs_write_seq_static(ctx, 0xc3, 0x93, 0x08, 0x93, 0x08);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x98);
	lcm_dcs_write_seq_static(ctx, 0xc4, 0x08);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xe9, 0x10, 0xff, 0xff, 0xff, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x85);
	lcm_dcs_write_seq_static(ctx, 0xc4, 0x80);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x86);
	lcm_dcs_write_seq_static(ctx, 0xa4, 0xb6);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x95);
	lcm_dcs_write_seq_static(ctx, 0xc4, 0x80);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x81);
	lcm_dcs_write_seq_static(ctx, 0xa4, 0x73);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xca);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x90, 0x11);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb7);
	lcm_dcs_write_seq_static(ctx, 0xf5, 0x1d);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x90);
	lcm_dcs_write_seq_static(ctx, 0xc3, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb1);
	lcm_dcs_write_seq_static(ctx, 0xf5, 0x11);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb3);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb2);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x0d);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb5);
	lcm_dcs_write_seq_static(ctx, 0xc5, 0x02);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xc2);
	lcm_dcs_write_seq_static(ctx, 0xf5, 0x42);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xd0);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x01);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xe0);
	lcm_dcs_write_seq_static(ctx, 0xce, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa1);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0xcc);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xa6);
	lcm_dcs_write_seq_static(ctx, 0xc1, 0x10);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x71);
	lcm_dcs_write_seq_static(ctx, 0xc0, 0x71, 0x01, 0x5f, 0x00, 0x22);
	lcm_dcs_write_seq_static(ctx, 0x00, 0xb0);
	lcm_dcs_write_seq_static(ctx, 0xca, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x07);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0xff, 0x00, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x00, 0x80);
	lcm_dcs_write_seq_static(ctx, 0xff, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x51, 0x00, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x53, 0x2c);
	lcm_dcs_write_seq_static(ctx, 0x55, 0x00);
	lcm_dcs_write_seq_static(ctx, 0x11);
	msleep(1);
	lcm_dcs_write_seq_static(ctx, 0x29);
	lcm_dcs_write_seq_static(ctx, 0x35, 0x00);
	msleep(20);
	lcm_dcs_write_seq_static(ctx, 0x51, 0xff, 0x0f);
}

static int lcm_disable(struct drm_panel *panel)
{
	struct lcm *ctx = panel_to_lcm(panel);

	if (!ctx->enabled)
		return 0;

	if (ctx->backlight) {
		ctx->backlight->props.power = FB_BLANK_POWERDOWN;
		backlight_update_status(ctx->backlight);
	}

	ctx->enabled = false;
	return 0;
}

static int lcm_unprepare(struct drm_panel *panel)
{
	struct lcm *ctx = panel_to_lcm(panel);

	if (!ctx->prepared)
		return 0;

	lcm_dcs_write_seq_static(ctx, 0x28);
	msleep(20);
	lcm_dcs_write_seq_static(ctx, 0x10);
	msleep(120);

	ctx->reset_gpio = devm_gpiod_get(ctx->dev, "reset", GPIOD_OUT_HIGH);
	if (!IS_ERR(ctx->reset_gpio)) {
		gpiod_set_value(ctx->reset_gpio, 0);
		devm_gpiod_put(ctx->dev, ctx->reset_gpio);
	}
	usleep_range(2000, 3000);

	ctx->bias_neg = devm_gpiod_get_index(ctx->dev, "bias", 1, GPIOD_OUT_HIGH);
	if (!IS_ERR(ctx->bias_neg)) {
		gpiod_set_value(ctx->bias_neg, 0);
		devm_gpiod_put(ctx->dev, ctx->bias_neg);
	}
	usleep_range(3000, 4000);

	ctx->bias_pos = devm_gpiod_get_index(ctx->dev, "bias", 0, GPIOD_OUT_HIGH);
	if (!IS_ERR(ctx->bias_pos)) {
		gpiod_set_value(ctx->bias_pos, 0);
		devm_gpiod_put(ctx->dev, ctx->bias_pos);
	}

	ctx->error = 0;
	ctx->prepared = false;
	return 0;
}

static int lcm_prepare(struct drm_panel *panel)
{
	struct lcm *ctx = panel_to_lcm(panel);
	int ret;

	if (ctx->prepared)
		return 0;

	ctx->bias_pos = devm_gpiod_get_index(ctx->dev, "bias", 0, GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->bias_pos))
		return PTR_ERR(ctx->bias_pos);
	gpiod_set_value(ctx->bias_pos, 1);
	devm_gpiod_put(ctx->dev, ctx->bias_pos);
	usleep_range(5000, 6000);

	ctx->bias_neg = devm_gpiod_get_index(ctx->dev, "bias", 1, GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->bias_neg))
		return PTR_ERR(ctx->bias_neg);
	gpiod_set_value(ctx->bias_neg, 1);
	devm_gpiod_put(ctx->dev, ctx->bias_neg);
	usleep_range(3000, 4000);

	tran_panel_i2c_write_bytes(0x00, 0x14);
	usleep_range(1000, 1500);
	tran_panel_i2c_write_bytes(0x01, 0x14);
	usleep_range(10000, 11000);

	lcm_panel_init(ctx);

	ret = ctx->error;
	if (ret < 0)
		lcm_unprepare(panel);

	ctx->prepared = true;
	return ret;
}

static int lcm_enable(struct drm_panel *panel)
{
	struct lcm *ctx = panel_to_lcm(panel);

	if (ctx->enabled)
		return 0;

	if (ctx->backlight) {
		ctx->backlight->props.power = FB_BLANK_UNBLANK;
		backlight_update_status(ctx->backlight);
	}

	ctx->enabled = true;
	return 0;
}

static const struct drm_display_mode default_mode_60hz = {
	.clock = 193483,
	.hdisplay = 720,
	.hsync_start = 788,
	.hsync_end = 792,
	.htotal = 808,
	.vdisplay = 1612,
	.vsync_start = 3957,
	.vsync_end = 3963,
	.vtotal = 3991,
};

static const struct drm_display_mode performance_mode_90hz = {
	.clock = 193435,
	.hdisplay = 720,
	.hsync_start = 788,
	.hsync_end = 792,
	.htotal = 808,
	.vdisplay = 1612,
	.vsync_start = 2626,
	.vsync_end = 2632,
	.vtotal = 2660,
};

static const struct drm_display_mode performance_mode_120hz = {
	.clock = 193726,
	.hdisplay = 720,
	.hsync_start = 788,
	.hsync_end = 792,
	.htotal = 808,
	.vdisplay = 1612,
	.vsync_start = 1964,
	.vsync_end = 1970,
	.vtotal = 1998,
};

static struct mtk_panel_params ext_params_60hz = {
	.pll_clk = 655,
	.data_rate = 1310,
	.cust_esd_check = 0,
	.esd_check_enable = 0,
	.physical_width_um = 69000,
	.physical_height_um = 158000,
	.output_mode = MTK_PANEL_DSC_SINGLE_PORT,
};

static struct mtk_panel_params ext_params_90hz = {
	.pll_clk = 655,
	.data_rate = 1310,
	.cust_esd_check = 0,
	.esd_check_enable = 0,
	.physical_width_um = 69000,
	.physical_height_um = 158000,
	.output_mode = MTK_PANEL_DSC_SINGLE_PORT,
};

static struct mtk_panel_params ext_params_120hz = {
	.pll_clk = 655,
	.data_rate = 1310,
	.cust_esd_check = 0,
	.esd_check_enable = 0,
	.physical_width_um = 69000,
	.physical_height_um = 158000,
	.output_mode = MTK_PANEL_DSC_SINGLE_PORT,
};

static int lcm_setbacklight_cmdq(void *dsi, dcs_write_gce cb, void *handle,
				 unsigned int level)
{
	bl_tb0[1] = (level >> 4) & 0xff;
	bl_tb0[2] = level & 0x0f;
	if (!cb)
		return -1;
	cb(dsi, handle, bl_tb0, ARRAY_SIZE(bl_tb0));
	return 0;
}

static struct drm_display_mode *get_mode_by_id(struct drm_connector *connector,
					       unsigned int mode)
{
	struct drm_display_mode *m;
	unsigned int i = 0;

	list_for_each_entry(m, &connector->modes, head) {
		if (i == mode)
			return m;
		i++;
	}
	return NULL;
}

static int mtk_panel_ext_param_set(struct drm_panel *panel,
				   struct drm_connector *connector,
				   unsigned int mode)
{
	struct mtk_panel_ext *ext = find_panel_ext(panel);
	struct drm_display_mode *m = get_mode_by_id(connector, mode);

	if (!m)
		return 1;

	if (drm_mode_vrefresh(m) == 120)
		ext->params = &ext_params_120hz;
	else if (drm_mode_vrefresh(m) == 90)
		ext->params = &ext_params_90hz;
	else if (drm_mode_vrefresh(m) == 60)
		ext->params = &ext_params_60hz;
	else
		return 1;

	return 0;
}

static int panel_ext_reset(struct drm_panel *panel, int on)
{
	struct lcm *ctx = panel_to_lcm(panel);

	ctx->reset_gpio = devm_gpiod_get(ctx->dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return PTR_ERR(ctx->reset_gpio);
	gpiod_set_value(ctx->reset_gpio, on);
	devm_gpiod_put(ctx->dev, ctx->reset_gpio);
	return 0;
}

static struct mtk_panel_funcs ext_funcs = {
	.reset = panel_ext_reset,
	.set_backlight_cmdq = lcm_setbacklight_cmdq,
	.ext_param_set = mtk_panel_ext_param_set,
};

static int lcm_get_modes(struct drm_panel *panel,
			 struct drm_connector *connector)
{
	struct drm_display_mode *mode_60, *mode_90, *mode_120;

	mode_120 = drm_mode_duplicate(connector->dev, &performance_mode_120hz);
	if (!mode_120)
		return -ENOMEM;
	drm_mode_set_name(mode_120);
	mode_120->type = DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED;
	drm_mode_probed_add(connector, mode_120);

	mode_90 = drm_mode_duplicate(connector->dev, &performance_mode_90hz);
	if (!mode_90)
		return -ENOMEM;
	drm_mode_set_name(mode_90);
	mode_90->type = DRM_MODE_TYPE_DRIVER;
	drm_mode_probed_add(connector, mode_90);

	mode_60 = drm_mode_duplicate(connector->dev, &default_mode_60hz);
	if (!mode_60)
		return -ENOMEM;
	drm_mode_set_name(mode_60);
	mode_60->type = DRM_MODE_TYPE_DRIVER;
	drm_mode_probed_add(connector, mode_60);

	connector->display_info.width_mm = 69;
	connector->display_info.height_mm = 158;

	return 3;
}

static const struct drm_panel_funcs lcm_drm_funcs = {
	.disable = lcm_disable,
	.unprepare = lcm_unprepare,
	.prepare = lcm_prepare,
	.enable = lcm_enable,
	.get_modes = lcm_get_modes,
};

static int lcm_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct device_node *dsi_node, *remote_node = NULL, *endpoint = NULL;
	struct lcm *ctx;
	int ret;

	dsi_node = of_get_parent(dev->of_node);
	if (dsi_node) {
		endpoint = of_graph_get_next_endpoint(dsi_node, NULL);
		if (endpoint) {
			remote_node = of_graph_get_remote_port_parent(endpoint);
			if (!remote_node)
				return -ENODEV;
		}
	}
	if (remote_node != dev->of_node)
		return -ENODEV;

	ctx = devm_kzalloc(dev, sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	mipi_dsi_set_drvdata(dsi, ctx);
	ctx->dev = dev;
	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_SYNC_PULSE |
			  MIPI_DSI_MODE_LPM | MIPI_DSI_MODE_NO_EOT_PACKET;

	ctx->bias_pos = devm_gpiod_get_index(dev, "bias", 0, GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->bias_pos))
		return PTR_ERR(ctx->bias_pos);
	devm_gpiod_put(dev, ctx->bias_pos);

	ctx->bias_neg = devm_gpiod_get_index(dev, "bias", 1, GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->bias_neg))
		return PTR_ERR(ctx->bias_neg);
	devm_gpiod_put(dev, ctx->bias_neg);

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return PTR_ERR(ctx->reset_gpio);
	devm_gpiod_put(dev, ctx->reset_gpio);

	ctx->prepared = true;
	ctx->enabled = true;

	drm_panel_init(&ctx->panel, dev, &lcm_drm_funcs, DRM_MODE_CONNECTOR_DSI);
	drm_panel_add(&ctx->panel);

	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		drm_panel_remove(&ctx->panel);
		return ret;
	}

	ret = mtk_panel_ext_create(dev, &ext_params_120hz, &ext_funcs, &ctx->panel);
	if (ret < 0)
		dev_err(dev, "mtk_panel_ext_create failed: %d\n", ret);

	return ret;
}

static void lcm_remove(struct mipi_dsi_device *dsi)
{
	struct lcm *ctx = mipi_dsi_get_drvdata(dsi);

	mipi_dsi_detach(dsi);
	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id lcm_of_match[] = {
	{ .compatible = "ft8057s,hdp,dsi,vdo,dpt,ctc,120hz,s666ln" },
	{ }
};
MODULE_DEVICE_TABLE(of, lcm_of_match);

static struct mipi_dsi_driver lcm_driver = {
	.probe = lcm_probe,
	.remove = lcm_remove,
	.driver = {
		.name = "ft8057s_hdp_dsi_vdo_dpt_ctc_120hz_s666ln",
		.of_match_table = lcm_of_match,
	},
};
module_mipi_dsi_driver(lcm_driver);

MODULE_DESCRIPTION("FocalTech FT8057S DPT/CTC HD+ 720x1612 120Hz DSI VDO panel driver (itel RS4 S666LN)");
MODULE_LICENSE("GPL");

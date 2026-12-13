# SPDX-License-Identifier: GPL-2.0
ccflags-y += -I$(src)/../tran_touch -I$(src)/../../include -Wno-error

obj-m += omnivision_td4160.o
omnivision_td4160-objs := \
	omnivision_tcm_zeroflash.o \
	omnivision_tcm_reflash.o \
	omnivision_tcm_device.o \
	omnivision_tcm_core.o \
	omnivision_tcm_touch.o \
	omnivision_transsion.o \
	omnivision_tcm_spi.o

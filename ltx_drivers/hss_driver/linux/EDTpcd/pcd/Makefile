include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := edt

CSOURCES := \
	libedt.c \
	chkbuf.c \
	edt_ss_vco.c \
	edt_vco.c \
	edt_error.c \
	edt_bitload.c \
	edt_mezzload.c \
	edt_xilinx.c \
	initedt.c \
	initpcd.c \
	libpdma.c \
	edt_bitfile.c \
	lib_adt7461.c \
	edt_trace.c \
	drv_fpga_load.c \
	libedtdma.c \
	lib_xfp_sfp.c \
	lib_two_wire.c \
	edt_optstring.c \
	lib_e3t3.c \
	edt_os_lnx.c \
	lib_ocm.c \
	ss_time_lib.c \
	edt_si5326.c \
	edt_si570.c \
	lib_net10g.c \
	lib_msdv.c \
	pciload_fn.c \
	libedt_timing.c \

CPPINCS := \
	-I/vobs/ltx_drivers \

WOPTIONS := -Wno-parentheses -Wno-switch -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

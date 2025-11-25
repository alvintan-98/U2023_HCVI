include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/service
COPY_SOURCES := \
	add_ltx_dirs \
	config_tester \
	getDefaultCals \
	th_pwr_on \

include /vobs/lc-comp/cosmos/environment/make/copy.mk


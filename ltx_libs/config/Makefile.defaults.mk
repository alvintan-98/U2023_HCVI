include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/../common/defaults
COPY_SOURCES := \
	XTerm \
	AcroRead \
	options.cfg	\
	dcv_options.cfg \

include /vobs/lc-comp/cosmos/environment/make/copy.mk


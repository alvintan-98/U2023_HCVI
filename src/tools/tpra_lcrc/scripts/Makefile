include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := tpra_compatibility
BIN_DEST := $(ARCH_DEST)/com

CPPDEFS := \
	-DLINUX_TARGET
	
CPPINCS := \
	-I.. \
	-I/vobs/release/include \
	-I/vobs/ltx_libs \
	-I/vobs/sys \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include

LIBS := \
	-lclasslib \
	-lltx_util \
	-lsys \
	-lstgcore_tpra \
	-lnsl \
        -lstgcore_uxi \
	-lcrypt \
	-lpthread \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

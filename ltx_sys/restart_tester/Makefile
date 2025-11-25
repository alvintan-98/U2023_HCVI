include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := restart_tester
BIN_DEST := $(ARCH_DEST)/com

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/release/include \
    -I/vobs/sys/tpra \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src/tools/tpra_lcrc \
	-isystem $(BOOST_DIR)/include \


LIBS := \
	-lsys \
	-lCosmLib \
	-lstgcore_tpra \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lstgcore_comm_utils \
	-lboost_unison_regex \
	-lboost_unison_filesystem \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk





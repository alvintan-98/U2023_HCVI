include /vobs/lc-comp/cosmos/environment/make/base.mk

ifneq "$(PRODUCT)" "uxi2evxa"
	TARGET    := classlib
endif
AR_TARGET := classlib

CPPDEFS := -DLINUX_TARGET

CPPINCS := \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include \
	-I/vobs/lc-comp \
	-I/usr/include/libxml2 \
	-isystem $(BOOST_DIR)/include \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \
	-I/vobs/lc-comp/cosmos \

CPPFLAGS := \
	-fno-builtin \
	-Wpointer-arith \

LIBS := \
	-lltx_util \
	-lcrypt \
	-lCosmLib \
	-lxml2 \
	-lboost_unison_filesystem \
	-lstgcore_comm_utils \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

ifeq "$(PRODUCT)" "uxi2evxa"
	-include /vobs/build/packages/stgcore_comm_utils.mk
	CPPINCS += $(stgcore_comm_utils_CXXFLAGS)
endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


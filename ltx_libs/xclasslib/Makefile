include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := -DLINUX_TARGET

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \

CPPFLAGS += \
	-fno-builtin \
	-fmessage-length=0 \
	-Werror \
	-fnon-call-exceptions \

LIBS := -lXmu

TARGET := xclasslib

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

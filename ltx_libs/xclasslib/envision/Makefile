include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := -DLINUX_TARGET

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \

CPPFLAGS += -Wextra -Wpointer-arith -Wconversion

WOPTIONS := -Wno-unused-variable

LIBS += -lXmu

TARGET := xclasslib_env

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

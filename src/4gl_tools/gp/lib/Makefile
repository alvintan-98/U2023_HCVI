include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := gp

CPPDEFS := \
	-D__WXGTK__ \

CPPINCS := \
	-I/vobs/src \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/include/wx-2.8/sx/stc \

LIBPATHS := \
	-L$(WX_DIR)/lib \

LIBS := \
	-lwx_gtk2-2.8

WOPTIONS := -Wno-parentheses -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET 		:= config_gem

CPPSOURCES := \
	config_gem.cpp \
#

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
#

CPPDEFS := \
	-DLTX_CODE \
	-DLINUX_TARGET \
	-DFLEXLM_VERSION_6 \
#

CPPINCS := \
	-Ilinux. \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/stage0/DevArea \
	-I/vobs/stage0/flexlm/v10.8.0.1/machind \


LIBPATHS := \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L/vobs/vendor/expat/linux/lib \
	-L$(ARCH_DEST)/lib \
	-L/usr/X11R6/lib \
	-Llinux/bin/evxa \
#

LIBS := \
	-lxclasslib \
	-lclasslib \
	-lltx_util \
	-pthread \
	-lcrypt \
	$(LM_O_LIBS) \
	$(FLEXLM_LIBS) \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-lXpm \


BIN_DEST = $(ARCH_DEST)/com
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

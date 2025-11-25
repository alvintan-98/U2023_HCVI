include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := optool

CPPSOURCES := \
    comments.cpp \
    counters.cpp \
    diagloginfo.cpp \
    diagnostics.cpp \
    eim.cpp \
    engr_prod.cpp \
    help.cpp \
    info.cpp \
    object.cpp \
    optool.cpp \
    pathname.cpp \
    performance.cpp \
    program.cpp \
    ss_opvar.cpp \
    ss_streams.cpp \
    states.cpp \
    streams.cpp \
    summary.cpp \
    testhead.cpp \
    SwTestObject.cpp \
    xpm_handling.cpp \
    ss_datalog.cpp \
    flowcontrol.cpp \

CPPFLAGS += -pthread

CPPDEFS := -DLINUX_TARGET

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I./linux \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vendor/expat/include \
	-I/usr/X11R6/include/X11 \
	-I/usr/include/X11 \
	-I/vobs/ui \
	-I/vobs/sys/include \
	-I/vobs/sys


LIBPATHS := \
	-L/usr/X11R6/lib \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \
	-L$(EXPATHOME)/linux/lib \

LIBS := \
	-lcrypt \
	-lltx_mtp_sun \
	-linterface \
	-lxclasslib \
	-lclasslib \
	-lltx_util \
	-lstgcore_uipc \
	-lpthread \
	-lCap \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-lexpat \
	-lXpm \
	-lCosmLib \
	-levxa \
	-lui \
	-lstgcore_tpra \
	-lstgcore_browser_support \


HELP_FILES = \
	optool_exit.hlp \
	optool_lot_info.hlp \
	optool_datalog.hlp \
	optool_save_as.hlp \
    gem_term_serv.hlp

APP_DEFAULT_FILES = \
	Optool \
	lot_info.cfg

HELP_TARGETS := $(addprefix $(TARGET_BASE)/common/help/optool/,$(HELP_FILES))
APP_DEFAULT_TARGETS := $(addprefix $(TARGET_DEST)/common/defaults/,$(APP_DEFAULT_FILES))


postbuild :: $(HELP_TARGETS) $(APP_DEFAULT_TARGETS) \
             $(ARCH_DEST)/help $(ARCH_DEST)/scripts $(ARCH_DEST)/defaults \
             $(TARGET_DEST)/common/scripts/show_url \
             $(TARGET_DEST)/common/defaults/optool.uic

$(ARCH_DEST)/help:
	cd $(ARCH_DEST) ; $(LN) -s -f ../common/help $@

$(ARCH_DEST)/scripts:
	cd $(ARCH_DEST) ; $(LN) -s -f ../common/scripts $@

$(ARCH_DEST)/defaults:
	cd $(ARCH_DEST) ; $(LN) -s -f ../common/defaults $@

$(TARGET_BASE)/common/help/optool/% : %
	$(copy-file)

$(TARGET_DEST)/common/defaults/% : %
	$(copy-file)

$(TARGET_DEST)/common/scripts/show_url : show_url
	$(copy-file)

BIN_DEST := $(ARCH_DEST)/com

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

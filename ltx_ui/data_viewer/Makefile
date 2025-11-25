include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET 		:= dataviewer

CPPSOURCES := \
	main.cpp \
	callbacks.cpp \
	creation.cpp \
	init.cpp \
	SwTestObject.cpp \
	xpm_handling.cpp \
	opadsl.cpp \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
        -I/vobs/src \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I./include \
	-I./linux \
	-I/vobs/vendor/expat/include \
	-I/usr/X11R6/include/X11 \
	-I/usr/include/X11 \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys/include

EXAMPLE_FILES := \
	DataViewer \

LIBPATHS := \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L$(ARCH_DEST)/$(LIB) \
	-L/usr/X11R6/lib \


LIBS := \
	-levxa \
	-lltx_mtp_sun \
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
	-lcrypt \
	-lexpat \
	-lXpm \
        -lstgcore_browser_support \
	-pthread \

prebuild :: $(TARGET_DEST)/common/defaults/DataViewer

$(TARGET_DEST)/common/defaults/DataViewer : DataViewer
	$(copy-file)

WOPTIONS := -Wno-char-subscripts -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

BIN_DEST := $(ARCH_DEST)/com
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk


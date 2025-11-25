include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET 		:= start_diags

CPPSOURCES := \
	start_diags.cpp \
	start_diagsDlg.cpp \
	versionmismatch.cpp \
	unloaddlg.cpp

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPDEFS := \
	-DLINUX_TARGET \
	-DGTK_NO_CHECK_CASTS \
	-D_FILE_OFFSET_BITS=64 \
	-D_LARGE_FILES \
	-D_LARGEFILE_SOURCE \
	-DLINUX \
	-D__WXGTK__ \

CPPINCS := \
	-Ilinux \
	-I. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ima/system/include \
	-isystem $(WX_LIBS_DIR)/wx/include/gtk2-ansi-release-2.8 \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-I/usr/include/glib-2.0 \
	-I/usr/lib64/glib-2.0/include \
	-I/usr/include/gtk-2.0 \
	-I/usr/lib64/gtk-2.0/include \
	-I/usr/include/atk-1.0 \
	-I/usr/include/cairo \
	-I/usr/include/pango-1.0 \
	-I/usr/include/pixman-1 \
	-I/usr/include/freetype2 \
	-I/usr/include/libpng12 \
	-pthread \
	-I/vobs/ui/common/idelib_wx \
	-I/vobs/sys/include

LIBPATHS := \
	-L$(WX_LIBS_DIR)

LIBS := \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-lwx_gtk2_sheet-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2-2.8 \
	-lwx_gtk2_stc-2.8 \
	-levxa \
	-lclasslib \
	-lCosmLib

BIN_DEST := $(ARCH_DEST)/com

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

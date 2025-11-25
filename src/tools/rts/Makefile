include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(TARGET_DEST)/common/bitmaps
COPY_SOURCES := $(wildcard rts_icons/*.png rts_icons/*.jpg)

HARU_DIR := /vobs/vendor/libharu/libharu/$(LOCAL_DEST)

TARGET := realTimeStats

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DNARROWPROTO \
	-DIGNORE_MENU_POST \
	-DGTK_NO_CHECK_CASTS \
	-D_FILE_OFFSET_BITS=64 \
	-D_LARGE_FILES \
	-D_LARGEFILE_SOURCE \
	-D__WXGTK__  \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DNARROWPROTO \
	-DIGNORE_MENU_POST \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

# This tool is always compiled with -O3 even when in debug mode (GCC allows such things)
ifeq "$(BUILD_TYPE)" "dbg"
    OPTIMIZATION_OPTIONS := -g -DDEBUG -O3
else
    OPTIMIZATION_OPTIONS := -O3
endif

CPPFLAGS += \
	-pthread \
	-mfpmath=sse \
	-msse2 \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_ui/evxa \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/usr/dt/include \
	-I/usr/openwin/include  \
	-isystem $(WX_LIBS_DIR)/wx/include/gtk2-ansi-release-2.8 \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-I$(HARU_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/release/include \

LIBPATHS := \
	-L$(WX_DIR)/lib \
	-L/usr/X11R6/lib \

LIBS := \
	$(HARU_DIR)/lib/libhpdf.a \
	-lX11 -lXmu \
	-lcrypt \
	-lnsl \
	-lwx_gtk2-2.8 \
	-lwx_gtk2_sheet-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2_stc-2.8 \
	-lwx_gtk2_gizmos-2.8 \
	-levxa \
	-lstgcore_uxi \
	$(LICENSING_LIBRARY_ARGS) \
	-lpng \
	-lz \
	-lstgcore_browser_support \

LDFLAGS += \
	-pthread \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk

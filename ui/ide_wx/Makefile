include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := TestTool

CPPDEFS := -D_FILE_OFFSET_BITS="64" -D__WXGTK__

CPPFLAGS += -pthread -fvisibility=hidden -fvisibility-inlines-hidden

PCH := PCH.h

HARU_DIR := /vobs/vendor/libharu/libharu/$(LOCAL_DEST)

CPPINCS := \
	-isystem /usr/include/atk-1.0 \
	-isystem /usr/include/glib-2.0 \
	-isystem /usr/include/gtk-2.0 \
	-isystem /usr/include/pango-1.0 \
	-isystem /usr/include/harfbuzz \
	-isystem /usr/lib64/glib-2.0/include \
	-isystem /usr/lib64/gtk-2.0/include \
	-isystem /usr/include/gdk-pixbuf-2.0 \
	-I/vobs/src/include \
	-I/vobs/ui/common/idelib_wx \
	-isystem $(HARU_DIR)/include \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos/ \
	-isystem /usr/include/libxml2 \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
	-isystem $(BOOST_DIR)/include \
	-isystem $(PLPLOT_DIR)/include/plplot \
	-I/vobs/ui \
	-I/vobs/sys \
	-isystem /usr/include/cairo \
	-isystem /usr/include/qt5 \

LIBPATHS := \
	-L$(WX_LIBS_DIR) \
	-L$(BOOST_LIB_DIR) \
	-L$(PLPLOT_DIR)/lib \

LIBS := \
	$(HARU_DIR)/lib/libhpdf.a \
	-lwx_gtk2_sheet-2.8 \
	-lwx_gtk2_propgrid-2.8 \
	-lwx_gtk2_stc-2.8 \
	-lwx_gtk2-2.8 \
	-lgtk-x11-2.0 \
	-lgdk-x11-2.0 \
	-lgobject-2.0 \
	-lglib-2.0 \
	-lLTXgui \
	-lboost_unison_serialization \
	-lboost_unison_filesystem \
	-lplplotd \
	-lplplotcxxd \
	-lplplotwxwidgetsd \
	-lqsastime \
	-lQt5Core \
	-lQt5Xml \
	-ldl \
	-lObjProc \
	-lstgcore_uipc \
	-lsv_uipc \
	-lTestProgramUtils \
	-lstgcore_fileapi \
	-lstgcore_lsp \
	-lsys \
	-lstgcore_tpra \
	-lstgcore_comm_utils \
	-lstgcore_crash_handler \
	-lutlResource \

TCL_FILES := \
	ltxc-procs.tcl \
	ltxc-tv-procs.tcl \
	ltxc-procs.gdb \

TCL_FILES_DEST := $(TCL_FILES:%=$(ARCH_DEST)/bin/%)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

XPMS := $(wildcard resources/*.xpm resources/*.png)
COPY_SOURCES := $(XPMS:resources/%=%)
COPY_SRC := resources

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
# We need to copy one extra file into a different location...

prebuild:: $(TCL_FILES_DEST)	

$(ARCH_DEST)/bin/ltxc-%:	scripts/ltxc-%
	$(copy-file)


clean::
	$(RM) -f $(TCL_FILES_DEST)



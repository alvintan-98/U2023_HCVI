include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := TestTool

CPPSOURCES := $(filter-out IdeLedBar.cpp, $(wildcard *.cpp))

CPPDEFS := -D_FILE_OFFSET_BITS="64" -D__WXGTK__

CPPFLAGS += -pthread -fvisibility=hidden -fvisibility-inlines-hidden

ifeq "$(MBITS)" "-m64"
QT_DIR := $(QT64_DIR)
else
QT_DIR := $(QT32_DIR)
endif

HARU_DIR := /vobs/vendor/libharu/libharu/$(LOCAL_DEST)



CPPINCS := \
	-I/usr/include/atk-1.0 \
	-I/usr/include/glib-2.0 \
	-I/usr/include/gtk-2.0 \
	-I/usr/include/pango-1.0 \
	-I/usr/lib/glib-2.0/include \
	-I/usr/lib/gtk-2.0/include \
	-I/usr/include/gdk-pixbuf-2.0 \
	-I/vobs/src/include \
	-I/vobs/ui/common/idelib_wx \
	-I$(HARU_DIR)/include \
	-I/vobs/lc-comp/cosmos/ \
	-I/usr/include/libxml2 \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(BOOST_DIR)/include \
	-isystem $(PLPLOT_DIR)/include/plplot \
	-isystem $(QT_DIR)/include \
	-I/vobs/ui \
	-I/usr/include/cairo \
	-I/vobs/src/test_program/utils \
	-I/vobs/src/fileapi \

LIBPATHS := \
	-L$(WX_LIBS_DIR) \
	-L$(BOOST_LIB_DIR) \
	-L$(PLPLOT_DIR)/lib \
	-L$(QT_DIR)/lib \
        -Wl,-rpath=$(QT_DIR)/lib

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
	-lCosmLib \
	-lplplotd \
	-lplplotcxxd \
	-lplplotwxwidgetsd \
	-lqsastime \
	-lgp \
	-lQt5Core \
	-lQt5Xml \
	-ldl \
	-lui \
	-lsys \
	-lsv_uipc \
	-Wl,--exclude-libs,libstgcore_encryption_interface.a -lstgcore_encryption_interface -lstgcore_qce \
	-lTestProgramUtils \
	-lstgcore_fileapi \
	-lstgcore_lsp \
	

TCL_FILES := \
	ltxc-procs.tcl \
	ltxc-tv-procs.tcl \
	ltxc-procs.gdb \

TCL_FILES_DEST := $(TCL_FILES:%=$(ARCH_DEST)/bin/%)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/motif_tool.mk

# We need to copy one extra file into a different location...

prebuild:: $(TCL_FILES_DEST)	

$(ARCH_DEST)/bin/ltxc-%:	ltxc-%
	$(copy-file)


clean::
	$(RM) -f $(TCL_FILES_DEST)



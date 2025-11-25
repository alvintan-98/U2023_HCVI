include /vobs/lc-comp/cosmos/environment/make/base.mk

# wxWidgets path definition
ifeq "$(BUILD_TYPE)" "dbg"
    WXLIBPATH := $(WX_DIR)/lib_debug
else
    WXLIBPATH := $(WX_DIR)/lib
endif

# 64 bit debug build of wxWidgets cases some problems
# therefore we have temporarily using release version
# unless the issue is fixed
ifeq "$(BUILD_BITS)" "64"
ifeq "$(BUILD_TYPE)" "dbg"
WXLIBPATH := $(WX_DIR)/lib
endif
endif


GDTEDITPATH := $(TARGET_DEST)/3pdi/$(ARCH_NAME)/tools/gdteditor
GDTEDITBIN := $(GDTEDITPATH)/bin
GDTEDITLIB := $(GDTEDITPATH)/lib
GDTEDITDOC := $(GDTEDITPATH)/doc
GDTEDITDATA := $(GDTEDITPATH)/data

TARGET := GDTEditor
BIN_DEST := $(GDTEDITBIN)


XML_FILES := \
	GdtLibrary.xml \

DOC_FILES := \
	GDTEditor_manual.doc \

SCRIPT_FILES := \
	launch_gdt_editor.csh \


SUPPORT_WX_LIBS := \
	libwx_gtk2-2.8.so.0 \


GDT_XML_FILES := $(XML_FILES:%=$(GDTEDITDATA)/%)
GDT_DOC_FILES := $(DOC_FILES:%=$(GDTEDITDOC)/%)
GDT_SCRIPT_FILES := $(SCRIPT_FILES:%=$(GDTEDITBIN)/%)
GDT_SUPPORT_WX_LIBS := $(SUPPORT_WX_LIBS:%=$(GDTEDITLIB)/%)


#CPPFLAGS += -w

CPPSOURCES := $(wildcard *.cpp)

CPPDEFS := \
	-D__WXGTK__ \

CPPINCS := \
	-I/vobs/src \
	-isystem $(WX_DIR)/include/wx-2.8 \
	-isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \

LIBPATHS := \
	-L$(WXLIBPATH)\
	-Wl,-rpath='$$ORIGIN'/../lib \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(ARCH_NAME)/$(LIB)/vendor \

LIBS := \
	-lwx_gtk2-2.8 \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

prebuild:: $(GDT_XML_FILES) $(GDT_DOC_FILES) $(GDT_SCRIPT_FILES) $(GDT_SUPPORT_WX_LIBS)

clean::
	$(RM) -f  $(GDT_XML_FILES) 
	$(RM) -f  $(GDT_DOC_FILES) 
	$(RM) -f  $(GDT_SCRIPT_FILES)
	$(RM) -f  $(GDT_SUPPORT_WX_LIBS)


$(GDTEDITDATA)/%: %
	$(copy-file)

$(GDTEDITDOC)/%: %
	$(copy-file)


$(GDTEDITBIN)/%: %
	$(copy-file)

$(GDTEDITLIB)/%: $(WXLIBPATH)/%
	$(copy-file)



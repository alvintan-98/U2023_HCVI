#------------------------------------------------------------------------------
#
# Common makefile for 3rd-party Qt-based tool developers.
#
#------------------------------------------------------------------------------

# Locations.

ARCH  := /bin/arch
CP    := /bin/cp
CUT   := /usr/bin/cut
CXX   := /usr/bin/g++
LD    := /usr/bin/g++
MKDIR := /bin/mkdir
RM    := /bin/rm
TR    := /usr/bin/tr
UNAME := /bin/uname

# Defaults.

ifndef KERNEL_RELEASE
	export KERNEL_RELEASE := $(shell $(UNAME) -r | $(CUT) -d- -f1)
endif

ifndef ARCH_TYPE
	export ARCH_TYPE := $(shell $(ARCH))
endif

ifndef ARCH_NAME
	export ARCH_NAME := $(ARCH_TYPE)_$(shell $(UNAME) | $(TR) "[A-Z]" "[a-z]")_$(KERNEL_RELEASE)
endif

ifndef GCC_VERSION
	export GCC_VERSION := $(shell $(CXX) -dumpversion)
endif

ifndef CUSTOMER_DIR
	export CUSTOMER_DIR := /opt/ltx/ltx_os
endif

ifndef QT_DIR
	export QT_DIR := /opt/ltx/Qt/v5.6.0/$(KERNEL_RELEASE)_m32/gcc-$(GCC_VERSION)
endif

ifeq ($(origin CPPSOURCES), undefined)
	CPPSOURCES := $(wildcard *.cpp)
endif

ifndef CPPOBJECTS
	CPPOBJECTS := $(CPPSOURCES:%.cpp=$(ARCH_NAME)/%.o)
endif

ifeq "$(BUILD_TYPE)" "dbg"
	OPTIMIZATION_OPTIONS := -g -DDEBUG
else
	OPTIMIZATION_OPTIONS := -O2 -DNDEBUG
endif

ifndef REVISION
    REVISION := 1.0
endif

ifndef TARGET_DEST
    TARGET_DEST := $(TARGET)
endif

CPPFLAGS := -std=c++2a -Werror=unused-local-typedefs

CPPINCS += \
	-I$(QT64_DIR)/include \
	-I$(QT64_DIR)/include/QtCore \
	-I$(QT64_DIR)/include/QtWidgets \
	-I$(CUSTOMER_DIR)/../3pdi/include \
	-I$(CUSTOMER_DIR)/unison/ltx/include \
	-I/usr/include/glib-2.0  \
	-I/usr/include/gtk-2.0  \
	-I/usr/lib/glib-2.0/include  \
	-I/usr/lib/gtk-2.0/include \

ifdef BOOST_DIR
CPPINCS += -isystem $(BOOST_DIR)/include
endif

LIBS += -lQt5Core -lQt5Gui -lQt5Widgets

LIBPATHS += \
	-L$(CUSTOMER_DIR)/lib64 \
	-Wl,-rpath=$(CUSTOMER_DIR)/lib64 \
	-L$(QT64_DIR)/lib \
	-Wl,-rpath=$(QT64_DIR)/lib \
	-Wl,-rpath=/usr/lib64/tls \

IDLC := $(CUSTOMER_DIR)/../3pdi/$(ARCH_NAME)/bin/idlc

ifeq ($(origin DOCSRCS), undefined)
	DOCSRCS := $(wildcard ../doc/*/*)
endif

PLUGIN_TOOL := ../../$(ARCH_NAME)/plugins/tools/$(TARGET_DEST)
DOC_DEST := ../../$(ARCH_NAME)/plugins/doc/$(TARGET_DEST)/$(REVISION)

DOCDESTS := $(DOCSRCS:%=$(DOC_DEST)/%)
DOCDESTS := $(subst ../doc/,,$(DOCDESTS))

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

build:: \
	$(PLUGIN_TOOL)/$(TARGET) \
	$(PLUGIN_TOOL)/config.xml \
	$(DOCDESTS) \

doc::

all:: build doc

$(PLUGIN_TOOL)/$(TARGET): $(CPPOBJECTS)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRELD) $(LD) -m64 -Wl,--no-undefined $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) -o $@

$(ARCH_NAME)/%.o: %.cpp
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) -m64 -Wall -Werror $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -fPIC -c -o $@ $^

%.cpp %.h: ../idl/%.idl
	$(IDLC) $^

$(PLUGIN_TOOL)/config.xml: config.xml
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination --preserve=mode $< $@

$(DOC_DEST)/%: ../doc/%
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination --preserve=mode $< $@

clean:
	$(RM) -rf $(ARCH_NAME)

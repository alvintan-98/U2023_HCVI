#------------------------------------------------------------------------------
#
# Common makefile for 3rd-party plugin developers.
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

ifndef BUILD_BITS
	export BUILD_BITS := 64
endif

ifneq "$(BUILD_BITS)" "32"
	MBITS := -m64
	LIB := lib64
else
	MBITS := -m32
	LIB := lib
endif


ifndef CUSTOMER_DIR
    export CUSTOMER_DIR := /opt/ltx/ltx_os
endif

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifndef CPPOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(ARCH_NAME)/%.o)
endif

ifndef INCLUDES
    INCLUDES := $(wildcard include/*.h)
endif

ifeq "$(BUILD_TYPE)" "dbg"
    OPTIMIZATION_OPTIONS := -g -DDEBUG
else
    OPTIMIZATION_OPTIONS := -O2 -DNDEBUG
endif

ifndef REVISION
    REVISION := 1.0
endif

CPPFLAGS := -std=c++2a -Werror=unused-local-typedefs

CPPINCS += \
    -I$(CUSTOMER_DIR)/../3pdi/include \
    -I$(CUSTOMER_DIR)/unison/ltx/include \
    -I$(CUSTOMER_DIR)/include \

ifdef BOOST_DIR
CPPINCS += -isystem $(BOOST_DIR)/include
endif

LIBS += -lplugins

LIBPATHS += -L$(CUSTOMER_DIR)/$(LIB)

IDLC := $(CUSTOMER_DIR)/../3pdi/$(ARCH_NAME)/bin/idlc

PLUGIN_DEST := ../../$(ARCH_NAME)/plugins/generic/required/$(TARGET)/$(REVISION)
DOC_DEST := ../../doc/plugins/$(TARGET)/$(REVISION)

DEST_INCLUDES := $(INCLUDES:%.h=$(PLUGIN_DEST)/%.h)

ifdef DO_GCOV
CXXFLAGS += -O0 -coverage -fprofile-arcs -ftest-coverage -fno-inline
LDFLAGS  += -fprofile-arcs -lgcov
endif



#------------------------------------------------------------------------------
# Rules to build the plugin library.
#------------------------------------------------------------------------------

all:: build doc

build:: $(PLUGIN_DEST)/lib$(TARGET).so $(DEST_INCLUDES)

%.so: $(CPPOBJECTS)
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRELD) $(LD) $(MBITS) $(LDFLAGS) $^ $(LIBPATHS) $(LIBS) -shared -o $@

$(ARCH_NAME)/%.o: %.cpp
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(MBITS) -Wall -Werror $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -fPIC -c -o $@ $^

%.cpp %.h: ../idl/%.idl
	$(IDLC) $^

$(PLUGIN_DEST)/%.h: %.h
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination --preserve=mode $< $@


#------------------------------------------------------------------------------
# Rules to build the plugin documentation.
#------------------------------------------------------------------------------

export OUTPUT_DIRECTORY := $(DOC_DEST)
export GENERATE_TAGFILE := $(DOC_DEST)/html/default.tags

ifndef GPDB_INCLUDE_DIR
    GPDB_INCLUDE_DIR := include
endif

ifndef INPUT
export INPUT := $(GPDB_INCLUDE_DIR)
endif

ifndef IMAGE_PATH
export IMAGE_PATH := $(INPUT)
endif

# Support for optional inhouse LTXC docgen
-include /vobs/sys/3pdi/make/inhouse/plugin.mk

ifdef PROJECT_NAME
doc:: $(PLUGIN_DEST)/include/$(TARGET).gpdb
else
doc::
endif

export PROJECT_NAME
export WARN_LOGFILE := UnisonAddons_doxy_warn.log

%.gpdb: $(wildcard *.cpp *.h)
	$(RM) -f $(WARN_LOGFILE)
	$(MKDIR) -p $(dir $@)
	$(MKDIR) -p $(OUTPUT_DIRECTORY)
	@echo Input: \"$(INPUT)\" - $(GPDB_INCLUDE_DIR) - IMG: \"$(IMAGE_PATH)\"
	$(CUSTOMER_DIR)/bin/gp_db_generator -s -external-doxy $(CUSTOMER_DIR)/../3pdi/make/plugin.doxyfile $@ $(OUTPUT_DIRECTORY)
	touch $(WARN_LOGFILE)
	cat $(WARN_LOGFILE)
	test ! -s $(WARN_LOGFILE)

#------------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------

clean::
	$(RM) -rf $(ARCH_NAME) $(DOC_DEST) $(PLUGIN_DEST)


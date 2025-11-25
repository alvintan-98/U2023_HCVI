#-----------------------------------------------------------------------------
#
# Common makefile for 3rd-party driver developers.
#
#------------------------------------------------------------------------------

# Locations.

ARCH  := /bin/arch
CP    := /bin/cp
CUT   := /usr/bin/cut
MKDIR := /bin/mkdir
PERL  := /usr/bin/perl
RM    := /bin/rm
TR    := /usr/bin/tr
UNAME := /bin/uname

# Defaults.

ifndef KERNEL_RELEASE
    export KERNEL_RELEASE := $(shell $(UNAME) -r | $(CUT) -d- -f1)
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
    CUSTOMER_DIR := /opt/ltx/ltx_os
endif

ifeq ($(origin CXX), default)
    CXX := /usr/bin/g++
endif

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

ifndef CPPOBJECTS
    CPPOBJECTS := $(CPPSOURCES:%.cpp=$(ARCH_NAME)/%.o)
endif

ifeq "$(BUILD_TYPE)" "dbg"
    OPTIMIZATION_OPTIONS := -g -DDEBUG_BUILD
else
    OPTIMIZATION_OPTIONS := -O2
endif

CPPFLAGS := -std=c++2a -Werror=unused-local-typedefs

CPPINCS += \
    -I$(CUSTOMER_DIR)/../3pdi/include \
    -I$(CUSTOMER_DIR)/unison/ltx/include \
    -I$(CUSTOMER_DIR)/include \

ifdef BOOST_DIR
CPPINCS += -isystem $(BOOST_DIR)/include
endif

ifeq ($(origin XMLSOURCES), undefined)
    XMLSOURCES := $(wildcard *.xml)
endif

ifndef REL_DEST
    REL_DEST := ../..
endif

ifndef REVISION
    REVISION := 1.0
endif

DEST_FOLDER := $(REL_DEST)/$(ARCH_NAME)/plugins/$(LIB_TYPE)/$(LOAD_TYPE)/$(FAMILY)/$(INSTRUMENT)/$(REVISION)/$(SUB_FOLDER)

ifdef DIAGS
DIAGS_XML := $(REL_DEST)/$(ARCH_NAME)/plugins/$(LIB_TYPE)/tasks/$(INSTRUMENT)/$(REVISION)/
    XML_DEST := $(XMLSOURCES:%.xml=$(DIAGS_XML)/%.xml)
else
	XML_DEST := $(XMLSOURCES:%.xml=$(DEST_FOLDER)/%.xml)
endif

ifdef DIAGS
    # This defines the link options needed to build a diag library.
    LIBPATHS += -L$(CUSTOMER_DIR)/$(LIB)
    # SPR 158672 - Remove RPATH, per discussion with Colm Gavin and Russ
    # Poffenberger.  Third-party libs should not have rpaths.
    # they please, a relative path is not possible in this instance.
    LIBNAMES += -lDcvApi
endif


#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------
first: all

ifdef LIB_NAME
build:: $(DEST_FOLDER)/lib$(LIB_NAME).so
clean::
	$(RM) -rf $(DEST_FOLDER)
endif

ifdef XML_DEST
build:: $(XML_DEST)
endif

doc:: 
all:: build doc

$(DEST_FOLDER)/lib$(LIB_NAME).so: $(CPPOBJECTS)
	$(MKDIR) -p $(dir $@)
	$(CXX) $(MBITS) $^ -shared $(LIBPATHS) $(RPATHS) $(LIBNAMES) -o $@

$(ARCH_NAME)/%.o:   %.cpp
	$(MKDIR) -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(MBITS) $(OPTIMIZATION_OPTIONS) -Werror $(CPPINCS) $(INCLUDE_DIRS) -fPIC -c -o $@ $<

ifdef TASKS_DEST
$(DIAGS_XML)/%.xml: %.xml
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination $< $@
clean::
	$(RM) -rf $(TASKS_DEST)
else
$(DEST_FOLDER)/%.xml: %.xml
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination $< $@
clean::
	$(RM) -rf $(DEST_FOLDER)
endif


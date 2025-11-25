#------------------------------------------------------------------------------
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

CPPFLAGS := -Werror=unused-local-typedefs

ifeq ($(origin XMLSOURCES), undefined)
    XMLSOURCES := $(wildcard *.xml)
endif

ifndef REL_DEST
    REL_DEST := ..
endif

ifndef XML_DEST
    XML_DEST := $(XMLSOURCES:%.xml=$(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/%.xml)
endif

ifndef NAME_FILTER_LIST
    NAME_FILTER_LIST := $(wildcard NameFilterList*)
endif

NAME_FILTER_BIN := $(patsubst %List,%Bin,$(NAME_FILTER_LIST))

ifndef CONFIGURATOR_RULES
    CONFIGURATOR_RULES := $(wildcard ConfiguratorRules*)
endif

CONFIGURATOR_RULES_BIN := $(patsubst %,%Bin,$(CONFIGURATOR_RULES))

ifdef DIAGS
    # This defines the link options needed to build a diag library.
    LIBPATHS += -L$(CUSTOMER_DIR)/lib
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
build:: $(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/lib$(LIB_NAME).so
clean::
	$(RM) -rf $(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)
endif

ifdef XML_DEST
build:: $(XML_DEST)
endif

ifdef NAME_FILTER_BIN
build:: $(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/$(NAME_FILTER_BIN)
endif

ifdef CONFIGURATOR_RULES_BIN
build:: $(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/$(CONFIGURATOR_RULES_BIN)
endif

doc:: 
all:: build doc

$(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/lib$(LIB_NAME).so: $(CPPOBJECTS)
	$(MKDIR) -p $(dir $@)
	$(CXX) -m32 $^ -shared $(LIBPATHS) $(RPATHS) $(LIBNAMES) -o $@

$(ARCH_NAME)/%.o:   %.cpp
	$(MKDIR) -p $(dir $@)
	$(CXX) $(CPPFLAGS) -m32 -std=c++0x $(OPTIMIZATION_OPTIONS) -Werror -I$(CUSTOMER_DIR)/include -I$(CUSTOMER_DIR)/unison/ltx/include $(INCLUDE_DIRS) -fPIC -c -o $@ $<

$(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/%.xml: %.xml
	$(MKDIR) -p $(dir $@)
	$(CP) --force --remove-destination $< $@

$(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/NameFilterBin: NameFilterList
	$(RM) -f $@
	$(CUSTOMER_DIR)/com/name_filter_compiler -a2b $< $@

$(REL_DEST)/$(ARCH_NAME)/$(LIB_TYPE)/$(DRIVER_NAME)/ConfiguratorRulesBin:	ConfiguratorRules
	$(RM) -f $@
	$(CUSTOMER_DIR)/com/rules_compiler $< $@

clean::
	$(RM) -rf $(ARCH_NAME)


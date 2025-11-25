#------------------------------------------------------------------------------
#
# Common makefile for 3rd-party driver developers.
#
#------------------------------------------------------------------------------

# Locations.

ARCH  := /bin/arch
MKDIR := /bin/mkdir
PERL  := /usr/bin/perl
TR    := /usr/bin/tr
UNAME := /bin/uname

# Defaults.

ifndef ARCH_NAME
    export ARCH_NAME := $(shell $(ARCH))_$(shell $(UNAME) | $(TR) "[A-Z]" "[a-z]")_$(shell $(UNAME) -r | $(PERL) -pe "s/-.*//")
endif

ifndef CUSTOMER_DIR
    CUSTOMER_DIR := /opt/ltx/ltx_os
endif

ifeq ($(origin CXX), undefined)
    CXX := /usr/bin/g++4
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

CPPFLAGS := -Werror=unused-local-typedefs


#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------

all:     $(ARCH_NAME)/lib$(INSTRUMENT_NAME).so

$(ARCH_NAME)/lib$(INSTRUMENT_NAME).so:  $(CPPOBJECTS)
	$(CXX) $^ -shared -o $@

$(ARCH_NAME)/%.o:   %.cpp
	$(MKDIR) -p $(ARCH_NAME)
	$(CXX) $(CPPFLAGS) $(OPTIMIZATION_OPTIONS) -Werror -I$(3PDI_PACKAGE_DIR)/include -I$(CUSTOMER_DIR)/include -I$(CUSTOMER_DIR)/include/cap -I$(CUSTOMER_DIR)/include/testerbus -I$(CUSTOMER_DIR)/include/instrument_generic -I$(CUSTOMER_DIR)/unison/ltx/include -fPIC -c -o $@ $<

clean:
	rm -rf $(ARCH_NAME)


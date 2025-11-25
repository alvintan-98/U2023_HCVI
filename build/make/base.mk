ifeq "$(OSTYPE)" "linux"
	slash = $(1)
	switch_include_opt = $(1)
	VOBS := "/vobs"
	include /vobs/lc-comp/cosmos/environment/make/base.mk
else

#------------------------------------------------------------------------------
# Variables
#------------------------------------------------------------------------------

ifndef VOBS
	VOBS := V:\$(shell cleartool.exe pwv -short)
endif

BUILD_TYPE := dbg

include $(VOBS)/build/make/paths.mk

ifeq "$(ARCH_NAME)" ""
	ARCH_NAME := $(shell $(VOBS)/build/scripts/win-ver.pl)
endif

DEBUG := d

#------------------------------------------------------------------------------
# Macros
#------------------------------------------------------------------------------

# Macro for converting slashes from linux to windows style
slash = $(subst /,\,$(1))

# Macro for converting -I to /I from linux to windows style
switch_include_opt = $(subst -I,/I,$(1))

#------------------------------------------------------------------------------
# Higest level targets
#------------------------------------------------------------------------------

all:	build test

build::

test::
endif

#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an idriver.
# It basically just extends the normal library.mk makefile.
#
# The LIB_DEST variable must be set before including this file.
#
# The TARGET, CPPDEFS, CPPINCS, CPPSOURCES and COPY_SOURCES variables may be
# set before including this file.
#
#------------------------------------------------------------------------------

# Variables.
# The default name of the library is the same as the name of the directory

ifeq ($(origin TARGET), undefined)
    PWD := $(shell pwd)
    TARGET := $(notdir $(PWD))
endif

ifeq ($(origin COPY_SOURCES), undefined)
    COPY_SOURCES := $(wildcard *.xml)
endif

# When PLUGIN_LIB_DEST is set, copy directly to the build area avoiding /vobs/release
# so plugin revision directories do not build up in the view and also so that no
# derived objects are created which would potentially blow up VOB DO pools with
# an infinite number of derived objects...ask SETI for details -brinaldo 2019-07-09

ifneq ($(origin PLUGIN_LIB_DEST), undefined)
    LIB_DEST := $(PLUGIN_LIB_DEST)
endif

COPY_DEST := $(LIB_DEST)

REL_ARCH_DEST := $(shell echo $(subst $(ARCH_DEST)/,,$(LIB_DEST)) | $(SED) -e "s/[^/]*/../g")

LIBPATHS := $(LIBPATHS) \
    -Wl,-rpath='$$ORIGIN'/$(REL_ARCH_DEST)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/$(REL_ARCH_DEST)/$(LIB)/vendor \

dumpy::
	@echo PLUGIN_LIB_DEST $(PLUGIN_LIB_DEST)
	@echo LIB_DEST $(LIB_DEST)
	@echo REL_ARCH_DEST $(REL_ARCH_DEST)
	@echo LIBPATHS $(LIBPATHS)

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Workaround for an incorrect compiler warning
CXXFLAGS := -fno-strict-aliasing

CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
    -I/vobs/source/include/user/ \
    -I/vobs/vars/include/user/ \
    -I/vobs/idrivers/include/user/ \
    -I/vobs/bifs/include/user \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/idrivers/include/user \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_ui \
    -I/vobs/objects/include \
    -I/vobs/objects/include/dev \
    -I/vobs/objects/include/user \
    -I/vobs/source/include \
    -I/vobs/source/include/user \
    -I/vobs/src/include \
    -I/vobs/vars/include \
    -I/vobs/vars/include/dev \
    -I/vobs/vars/include/user \
    -I/vobs/source/plugins/include \

WOPTIONS := -Wno-unused-variable

TARGET:= pdadd
PROJECT_NAME := Pixel PD1x & PD2x Funtional Test Enhancement 
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/generic/required/pdadd/$(PDADD_REVISION)
LIBS:= -lplugins
LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild:: $(ARCH_DEST)/plugins/generic/required/pdadd/$(PDADD_REVISION)/include/PixelAdd.h

$(ARCH_DEST)/plugins/generic/required/pdadd/$(PDADD_REVISION)/include/PixelAdd.h: include/PixelAdd.h
	$(copy-file-without-doxygen)

DOC_REVISION := $(PDADD_REVISION)
include /vobs/lc-comp/cosmos/environment/make/driver_doc.mk

#-----------------------------------------------------------------------------
# Rules to clean up.
#------------------------------------------------------------------------------
clean::
	$(RM) -rf $(DOC_DEST) $(LIB_DEST)

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := wdsp_dig
TARGET:= LTXC_PHX_WDSP
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(RF_REVISION)

LIBS:= -lPhxInfrastruc -lWDSPDIGSupport

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/$(INSTRUMENT)/$(RF_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/$(INSTRUMENT)/$(RF_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := $(wildcard firmwareLoader/*.xml firmwareLoader/*.txt)

COPY_DEST := $(PLUGIN_LIB_DEST)

include /vobs/lc-comp/cosmos/environment/make/copy_no_links.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk

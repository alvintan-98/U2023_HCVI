include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS=1
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \
	-isystem $(BOOST_DIR)/include \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := clipon
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_CLIPON
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/clipon/$(CLIPON_REVISION)

LIBS:= -lPhxTailorInfra

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

COPY_SOURCES := CdbInstrumentDepends.xml
COPY_DEST := $(TARGET_DEST)/common/fpga/clipon
include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

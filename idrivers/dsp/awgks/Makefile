include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

DRIVER_TYPE := optional

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/$(DRIVER_TYPE)/dsp/awgks/$(PXI_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DEXCLUDE_DATACORE\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/config/pxi_M9336A \
	-I/vobs/idrivers/support_lib \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

#LIBPATHS := \
#	-L/vobs/release/$(ARCH_NAME)/plugins/config/optional/PXI/KS_PXI_M9336A/$(PXI_REVISION) \
#	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PXI/KS_PXI_M9336A/$(PXI_REVISION) \

LIBS := -lscpi_support

COPY_SOURCES:= $(wildcard *.xml)

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

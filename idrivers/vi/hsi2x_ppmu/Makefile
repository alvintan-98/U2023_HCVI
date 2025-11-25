include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

DRIVER_TYPE:= optional
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/vi/hsi2x_ppmu/$(HSI1X_REVISION)

CPPDEFS:= -DDIAMOND_LINUX

CPPINCS := \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/ \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

LIBS:= \
	-lUTLSupport -lTesterBus

COPY_SOURCES:= $(wildcard *.xml)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

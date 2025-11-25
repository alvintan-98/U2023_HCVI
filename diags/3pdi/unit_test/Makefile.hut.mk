include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := DcvApiPpmuMeterHUT.cpp
UTSO_SOURCES := DcvApiPpmuMeterLib.cpp
COPY_FILES   := $(wildcard *.qfc *.una) README.txt

UTSO_LIBS :=  \
	-L$(ARCH_DEST)/extm/ovi/lib -loem_g \
	-lDcvApi -ldiags -lcal_support -lTesterBus -lInstrGeneric


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DSTAGE=3 -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/diags/include/dev \
	-I/vobs/idrivers/system/diag \
	-I/vobs/src/diags/reporting \
	-I/vobs/diags/include \
	-I/vobs/diags/instruments/thctl \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core/instrument_generic/generic \
	-I/vobs/methods/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/hut.mk

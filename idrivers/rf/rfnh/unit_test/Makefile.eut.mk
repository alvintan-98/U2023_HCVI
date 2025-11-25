include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := TestRFNHEUT.cpp
UTSO_SOURCES := TestRFNHLibEUT.cpp

UNISON_CONFIG   := unison_config


COPY_FILES   := \
	TestRFNHLibEUT.utso \
	TestRFNH.uno \
	TestRFNHEUT.err \

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \

LIBS := -lUTLSupport -lDMDServices \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

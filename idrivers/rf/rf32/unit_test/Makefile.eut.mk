include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := \
		TestRF32HBEUT.cpp \
		TestRF32HmmEUT.cpp \
		TestRF32EUT.cpp \

UTSO_SOURCES := \
		TestRF32LibEUT.cpp \
		TestRF32HmmLibEUT.cpp \

COPY_FILES   := \
	TestRF32LibEUT.utso \
	TestRF32HmmLibEUT.utso \
	TestRF32.uno \
	TestRF32HB.uno \
	TestRF32Hmm.uno \
	TestRF32EUT.err.xs \
	RFCalSample.s2p \
	$(wildcard *EUT.err.*) \

CPPDEFS := -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DEXCLUDE_DATACORE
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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/release/include \
	-I. \


LIBS := -lUTLSupport -lDMDServices

UTSO_LIBS += \
	$(LICENSING_LIBRARY_ARGS)

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

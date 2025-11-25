include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := TestHsioDatasetEUT.cpp \
				TestHsioPinModesEUT.cpp \
				TestHsioJitterEUT.cpp \
				TestHsioLevelEUT.cpp \
				TestHsioSequenceEUT.cpp \
				TestHsioEyeEUT.cpp

UTSO_SOURCES := TestHsioDatasetLIB.cpp \
				TestHsioPinModesLIB.cpp \
				TestHsioJitterLIB.cpp \
				TestHsioLevelLIB.cpp \
				TestHsioSequenceLIB.cpp \
				TestHsioEyeLIB.cpp

COPY_FILES   := \
	TestHsioDatasetEUT.uno \
	TestHsioLevelEUT.uno \
	TestHsioJitterEUT.uno \
	TestHsioPinModesEUT.uno \
	TestHsioDatasetEUT.err \
	TestHsioLevelEUT.err \
	TestHsioJitterEUT.err \
	TestHsioSequenceEUT.uno \
	TestHsioSequenceEUT.err.phx \
	TestHsioSequenceEUT.err.xs  \
	TestHsioSequenceEUT.err.xssb3  \
	TestHsioEyeEUT.uno \
	TestHsioEyeEUT.err \
	TestHsioPinModesEUT.err.phx \
	TestHsioPinModesEUT.err.xs \
	TestHsioPinModesEUT.err.xssb3

CPPDEFS := \
    -DC_PLUSPLUS \
    -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB \
    -DEXCLUDE_DATACORE \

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
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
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
	-I/vobs/idrivers/support_lib/hsio \
	-I/vobs/idrivers/serdes/hsio \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

UTSO_LIBS := -lhsio_support

include /vobs/lc-comp/cosmos/environment/make/eut.mk

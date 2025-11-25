include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := cpiconfig

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/config/systems \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/idrivers/config/infrastructures \

LIBS := \
	-lPhxInfrastruc \
	-lInstrGeneric \
	-lTesterBus \
	-lCoreLib \
	-lCapWorker \
	-lCap \
	-lCosmLib \

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

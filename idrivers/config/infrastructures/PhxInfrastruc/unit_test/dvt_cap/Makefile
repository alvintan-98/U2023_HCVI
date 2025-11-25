include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := dvt_cap

CPPINCS := \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/idrivers/config/systems/phx_system \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/cosmos \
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


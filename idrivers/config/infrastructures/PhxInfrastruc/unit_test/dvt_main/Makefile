include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := dvt_main

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/idrivers/config/infrastructures \
	-I/vobs/idrivers/XDB/Phoenix/derived \

LIBPATHS += -Wl,-rpath='$$ORIGIN'/../../../../../../../../../../x86_64_linux_5.14.0/lib64
LIBS := \
	-lPhxInfrastruc \
	-lXseriesInfrastruc \
	-lInstrGeneric \
	-lTesterBus \
	-lCoreLib \
	-lCapWorker \
	-lCap \
	-lCosmLib \

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

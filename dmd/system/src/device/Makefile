include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDDevice

CPPSOURCES := \
	CInstrumentInfoImp.cpp \
	CSCMessageDriverInterface.cpp \
	CSCRM_ResMap.cpp \
	CSCRM_InstrumentTypeInfoImpl.cpp \
	CSCRM_ResourceInfoImpl.cpp \
	CSCRM_SigChannelPairsImpl.cpp \
	CSCRM_SigSiteMapImpl.cpp \
	CSCRM_ResChannelPairImpl.cpp \
	CSCRM_SigChannelPairImpl.cpp \
	CSCRM_ScanChainMapImpl.cpp \
	CSCTHConfigMap.cpp \
	CSCTesterMode.cpp \
	regsim/CSCRegSimRegister.cpp \
	regsim/CSCRegSimDefaultDumper.cpp \
	regsim/CSCRegSimManager.cpp \
	regsim/CSCWriteEnableBitMap.cpp \
	regsim/CSCRegSimManagerDump.cpp \
	regsim/CSCRegSimLocalBus.cpp \
	regsim/CSCRegSimDPIN96Memory.cpp \
	regsim/CSCRegSimActPropMgr.cpp \
	regsim/CSCRegSimActPropClasses.cpp \
	regsim/CSCRegSimPVS.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/device/regsim \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I$(XERCES_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := \
	-lDMDcscCommon \
	-lPhxAdaptDInfra \
	-lpthread

WOPTIONS := -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

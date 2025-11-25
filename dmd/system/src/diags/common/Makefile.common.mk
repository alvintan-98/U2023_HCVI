include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDDiagCommon

CPPSOURCES := \
	CardImpCreator.cpp \
	CSCDiagSigGroup.cpp \
	CSCDiagTestParams.cpp \
	CSCDpsDiagUtility.cpp \
	DcTaskDoneServer.cpp \
	DibuTriggerRouter.cpp \
	DiagDisplayUtil.cpp \
	DisplayInterface.cpp \
	SMCSupport.cpp \
	dcTaskBase.cpp \
	PhoenixTriggerRouter.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/diags/common \
	-I/vobs/dmd/system/include/dc \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

CPPDEFS := \
	-DDIAMOND_LINUX \
	-DRHEL4 \
	-DLINUX \
	-DADC_9_TO_10_5_CHANGE

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := -lDMDServices -lCosmLib

WOPTIONS := -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

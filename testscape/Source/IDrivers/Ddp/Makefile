include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = ddp$(DBG_SUFFIX)

CPPSOURCES := \
	$(IDRIVERS_PATH)/Dpc/Dpc.cpp \
	$(IDRIVERS_PATH)/Dpc/DpcIDriver.cpp	\
	$(IDRIVERS_PATH)/Dpc/DpcBoard.cpp \
	$(IDRIVERS_PATH)/Dsq/Dsq.cpp \
	$(IDRIVERS_PATH)/Dsq/DsqIDriver.cpp \
	$(IDRIVERS_PATH)/Dsq/DsqBoard.cpp \
	$(IDRIVERS_PATH)/Hvdp/HvdpIDriver.cpp \
	$(IDRIVERS_PATH)/Hvdp/Hvdp.cpp \
	$(IDRIVERS_PATH)/Hvdp/HvdpBoard.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcSys.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcARAM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcBase.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcCRef.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcHRAM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcLVM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcPEControl.cpp	\
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcPEMeasure.cpp	\
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcPinControl.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcRRAM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcSRAM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DpcSys/DpcSVM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqSys.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqBase.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqControl.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqHRAM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqLVM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqSVM.cpp \
	$(IDRIVERS_PATH)/DynamicDigital/DsqSys/DsqTMU.cpp \
	DdpPinList.cpp \
	DdpAIDriver.cpp	\
	DdpDIDriver.cpp	\
	DdpLIDriver.cpp	\
	DdpVCDExport.cpp \
	DdpSharedData.cpp \
	Ddp.cpp \
	DdpDsqList.cpp \

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Dpc \
	-I/vobs/testscape/Source/IDrivers/Dsq \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \

CPPFLAGS += \
	-fno-builtin \

HOSTTYPE=unix
OSTYPE=$(shell uname)

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-D${HOSTTYPE} \
	-D${OSTYPE} \

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

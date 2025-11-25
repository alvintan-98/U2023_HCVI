include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

TARGET = oem$(DBG_SUFFIX)

SRCFILES := \
	IDriver.cpp \
	HWBusSemaphore.cpp \
	GIDrivers.cpp \
	InitTester.cpp \
	StepBusIo.cpp \
	StepBus1Io.cpp \
	StepBus2Io.cpp \
	StepBus2TesterBus.cpp \
	StepBusSim.cpp \
	TesterApi.cpp \
	Sequencer.cpp \
	Sequencer1.cpp \
	Sequencer2.cpp \
	CXEEProm.cpp \
	CXPropertySet.cpp \
	GDTXInstrument.cpp \
	UnitStrings.cpp \
	Rs232Io.cpp

CPPSOURCES := \
	Sba/SbaIDriver.cpp \
	Sba/Sba.cpp \
	Sba/Dtt.cpp \
	Sba/SbaBoard.cpp \
    Sba/SbaPropertySet.cpp \
    Sba/SsbaPropertySet.cpp \
    Sba/TesterPropertySet.cpp \
	Sba/GDT_Tester.cpp \
	Sba/GDT_Sba.cpp \
	SequencerMapper.cpp \
	Sme/SmeIDriver.cpp \
	Sme/Sme.cpp \
	Sme/ISmeGpib.cpp \
	Sme/SmeBox.cpp \
	MeterMan/MeterManIDriver.cpp \
	MeterMan/MeterMan.cpp \
	MeterMan/NrpSensor.cpp \
	$(SOURCE_PATH)/Core/StepDll/StepDll.cpp \
    $(SOURCE_PATH)/Core/StepDll/EEProm.cpp \
	$(SOURCE_PATH)/Core/StiUtil/UnitConvert.cpp \
	$(SOURCE_PATH)/Core/StiUtil/StiException.cpp \
	$(SOURCE_PATH)/Core/StiUtil/PolymorphVector.cpp \
	$(SOURCE_PATH)/Core/StiUtil/PhxXAdapterUtils.cpp \
	Inventory/TestHeadBoard.cpp \
	Inventory/FlashHeader.cpp \
	Inventory/InstrumentConfig.cpp \
	Inventory/Box.cpp \
	Inventory/StiArchive.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/TraceMessage.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/DeviceTestObject.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/SystemInit.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/ModeVar.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/ISharedMemory.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/DataTransfer.cpp \
	$(SOURCE_PATH)/Core/SolarisPort/GDTShared.cpp \
	$(SOURCE_PATH)/Core/MathLib/CComplex.cpp \
	$(SOURCE_PATH)/Core/MathLib/Complex.cpp \
	$(SOURCE_PATH)/Core/MathLib/curveFit.cpp \
	$(SOURCE_PATH)/Core/MathLib/ExcpMath.cpp \
	$(SOURCE_PATH)/Core/MathLib/fftFunctions.cpp \
	$(SOURCE_PATH)/Core/MathLib/FindStableTime.cpp \
	$(SOURCE_PATH)/Core/MathLib/NtwkParams.cpp \
	$(SOURCE_PATH)/Core/MathLib/rfMath.cpp \
	$(SOURCE_PATH)/Core/MathLib/Sparams.cpp \
	$(SOURCE_PATH)/Core/MathLib/STParam.cpp \
	$(SOURCE_PATH)/Core/MathLib/Tparams.cpp \
	Gpib/GpibIDriver.cpp \
	Gpib/Gpib.cpp \
	FX1/Pecfx.cpp \
	FX1/PecfxBoard.cpp \
	FX1/Pechv.cpp \
	FX1/PechvBoard.cpp \
	FX1/Pechs.cpp \
	FX1/PechsBoard.cpp \
	FX1/Pechd.cpp \
	FX1/PechdBoard.cpp \
	FX1/PecUnknown.cpp \
	FX1/PecUnknownBoard.cpp \
	FX1/Tmbdfx.cpp \
	FX1/TmbdfxBoard.cpp \
	FX1/FxStub.cpp \
	FX1/FXLoadUnix.cpp \
	Hsio/Hsio.cpp \
	Hsio/HsioBoard.cpp \
	$(SRCFILES) \

CXXSOURCES := GDT_Instrument.cxx

CPPINCS := \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/HssDll/UnixInclude \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/Envision/Include \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/Gpib \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/testscape/Source/IDrivers/Ddp \
	-I/vobs/testscape/Source/IDrivers/FX1 \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/testscape/Include \
	-I/vobs/testscape/Extm \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/build/include \
	-I/vobs/ltx_sys/ \
	-I/vobs/ltx_mtp/evx_include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_drivers/ltxgpib \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I$(GPIB_DIR) \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/externalbus \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/src/diags/reporting \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_mtp/mtplib \

CPPFLAGS += \
	-fno-builtin \
	-Wno-deprecated-declarations

HOSTTYPE=unix
OSTYPE=$(shell uname)

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-D${HOSTTYPE} \
	-D${OSTYPE} \
	\
	-DTRACE_STEPBUSIO \
	-DSTI_UTIL_API=""

LIB_DDP_CORE_PATH = \
	-L/vobs/ltx_drivers/msd/lib \

LIB_DDP_CORE = \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils \

# ORIGIN is added later in the include's
LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	$(LIB_DDP_CORE_PATH) \
	$(LIB_DDP_CORE) \

LIBS := \
	$(LIB_DDP_CORE) \
	-lovi$(DBG_SUFFIX) \
	-lhvvi$(DBG_SUFFIX) \
	-lawghsb$(DBG_SUFFIX) \
	-lltxrfftw \
	-lltxfftw \
	-lhcovi$(DBG_SUFFIX) \
	-ldighsb$(DBG_SUFFIX) \
	-ldsp$(DBG_SUFFIX) \
	-ldsphr$(DBG_SUFFIX) \
	-lqtmu$(DBG_SUFFIX) \
	-lqfvi$(DBG_SUFFIX) \
	-ldctm$(DBG_SUFFIX) \
	-lddp$(DBG_SUFFIX) \
	-lhss \
	-ldl \
	-lltxgpib \
	-lInstrGeneric -lTesterBus -lRackInfrastruc -lCoreLib -lCapWorker -lCap -lCosmLib -lExternalBus \
	-lGpibWrapper
#

XML_FILES := $(wildcard */*.xml)

XML_DEST := $(ARCH_DEST)/../common/gdt_support

prebuild:: xml_depends.mk

xml_depends.mk: $(XML_FILES)
	$(PERL) gen_xml_depends $^ > $@

DEST_XML_FILES := 

# xml_depends.ml is generated so -include makes sure it doesn't error when it
# does nto exist (prebuild). This is used to specify the destination when there
# is a directory level difference from here to there -brinaldo 2012-04-30

-include xml_depends.mk

postbuild:: $(DEST_XML_FILES) $(ARCH_DEST)/gdt_support

$(ARCH_DEST)/gdt_support:
	$(LN) -s -f ../common/gdt_support $(ARCH_DEST)/gdt_support

clean::
	rm -f $(DEST_XML_FILES)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

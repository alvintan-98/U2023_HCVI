include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := PhxInfrastruc

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/embedded \
	-I/vobs/embedded/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/ima/system/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src \
	-I$(VALGRIND_DIR)/include \
	-I/vobs/release/include \

CPPSOURCES:= $(wildcard */*.cpp)

LIBS:= -lInstrGeneric -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lInfrastrucSupport -lsys -lstgcore_licensing_client

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	databus/InstrumentFactory.h \
	databus/InstrumentPciFabric.h \
	databus/CPInativeModule.h \
	databus/CPInModule.h \
	databus/CpiDcSyncControl.h \
	databus/CpiEep.h \
	databus/CpiFpga.h \
	databus/CpiI2c.h \
	databus/CpiJTagPort.h \
	databus/CpiRegisterBus.h \
	databus/CpiRegMirror.h \
	databus/CpiSpi.h \
	databus/CpiTestSupport.h \
	databus/SpiCpiRegBus.h \
	eventbus/CpiBasicUserEvAction.h \
	eventbus/CpiEventLink.h \
	eventbus/CPInEvents.h \
	eventbus/ImaEvent.h \
	globals/PhxResourceHelper.h \
	independent/ICpiFabric.h \
	independent/ICpiFrontEnd.h \
	independent/ICpiInstFactory.h \
	itaconnect/InstrPowerIta.h \

COPY_DEST    := $(TARGET_DEST)/3pdi/include/config/infrastructures/PhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

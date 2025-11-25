include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DmdInfrastruc

CPPDEFS:= \
	\
	\
	-DC_PLUSPLUS \
	-DLINUX \

CPPINCS := \
	-I/vobs/dmd/distribution/PciAccess/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

CPPSOURCES:= $(wildcard */*.cpp)

LIBS:= -lInstrGeneric -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lInfrastrucSupport

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	databus/InstrumentFactory.h \
	databus/BusSM.h \
	databus/DmdCfgEep.h \
	databus/DmdIdTranslator.h \
	databus/DmdPciDevice.h \
	databus/DmdRegisterBus.h \
	globals/DmdResourceHelper.h \
	databus/DmdSimRegMapper.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/config/infrastructures/DmdInfrastruc

include /vobs/lc-comp/cosmos/environment/make/copy.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDacCalManager

CPPSOURCES := \
	CalibrationHeader.cpp \
	CalFileName.cpp \
	CalUtility.cpp \
	ChannelBasedFixtureCalContainer.cpp \
	CSCCalibrationIOFactory.cpp \
	CSCXmlFileReader.cpp \
	DOMTreeErrorReporter.cpp \
	Dpin96AcCalReader.cpp \
	Dpin96AcCalFileReaderImp.cpp \
	Dpin96AcCalNvmImp.cpp \
	Dpin96TgCalContainer.cpp \
	Dpin96VernierCalibrationFileIO.cpp \
	Dpin96VernierCalData.cpp \
	Dpin96VernierCalibrationEEPROMIO.cpp \
	FixtureCalContainer.cpp \
	FixtureCalDefaulImp.cpp \
	FixtureCalFileReaderImp.cpp \
	FixtureCalReader.cpp \
	InterconnectCalContainer.cpp \
	InterconnectCalDefaultImp.cpp \
	InterconnectCalReader.cpp \
	InterconnectCalFileReaderImp.cpp \
	InterModuleCalContainer.cpp \
	InterModuleCalFileReaderImp.cpp \
	InterModuleCalReader.cpp \
	InterSlotCalFileReaderImp.cpp \
	InterSlotCalContainer.cpp \
	InterSlotCalReader.cpp \
	OmniTgCalToFormatAdrsMapImp.cpp \
	OmniTgEventTypesImp.cpp \
	SignalBasedFixtureCalContainer.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/rtlib \
	-I$(XERCES_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \


CPPDEFS := \
	-D__WXGTK__ \
	-DDIAMOND_LINUX \
	-DLINUX \
	-DCS_OS_LINUX \
	-DRHEL4

CPPFLAGS += -Werror -Wall

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBPATHS := \
	-L/vobs/dmd/distribution/wxWidgets/2.8.0/lib_rhel4 \
	-L/usr/local/GTK/2.10/lib

LIBS := \
	-lDMDEEPROM \
	-lDMDDevice \
	-lDMDcscCommon \
	-lPhxAdaptDInfra \
	-lCoreLib \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

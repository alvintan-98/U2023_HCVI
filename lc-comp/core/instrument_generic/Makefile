include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET= InstrGeneric

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

CPPSOURCES:= $(wildcard */*.cpp)
CSOURCES  := $(wildcard */*.c)

LIBS := -lTesterBus -lCoreLib -lCapWorker -lCap -lCosmLib -lusb-1.0

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild::	$(ARCH_DEST)/python/InstrGeneric.py

$(ARCH_DEST)/python/InstrGeneric.py:	capconnect/InstrGeneric.py
	$(copy-file)

COPY_SOURCES := \
	caldata/CalDataCharacterizer.h \
	eeprom/Eeprom.h \
	fpga/Fpga.h \
	fpga/FpgaLoader.h \
	fpga/FpgaParser.h \
	fpga/JTagEepFpga.h \
	fpga/JTagEepLoader.h \
	fpga/JTagFpga.h \
	fpga/JTagLoader.h \
	fpga/SpiFlashFpga.h \
	fpga/SpiFlashLoader.h \
	generic/IdEeprom.h \
	generic/InstrumentBusSM.h \
	generic/Instrument.h \
	generic/InstrumentHistory.h \
	generic/InstrumentModule.h \
	generic/SensorMgr.h \
	i2c/I2cBus.h \
	i2c/I2cDeviceScanner.h \
	i2c/I2cEepromT0.h \
	i2c/I2cEepromT1.h \
	i2c/I2cEepromAuto.h \
	i2c/I2cExpander.h \
	i2c/I2cGpio.h \
	i2c/I2cPca9501.h \
	i2c/I2cTempLM75.h \
	jtag/JTagAccess.h \
	jtag/JTagDevBase.h \
	jtag/JTagDevChain.h \
	jtag/JTagDevice.h \
	jtag/JTagMaster.h \
	jtag/JTagPort.h \
	jtag/JTagSvfParser.h \
	pci/PciDevice.h \
	pci/Plx8112.h \
	pci/Plx9656.h \
	pci/PlxRegisterBus.h \
	spi/SpiBus.h \
	spi/SpiEeprom.h \
	spi/SpiFlash.h \
	spi/SpiFlashX25.h \
	srec/SRecParser.h \
	testsupport/RegisterObj.h \
	testsupport/TestHydrant.h \
	usb/USB_Port.h \
	usb/USB_Device.h \


COPY_DEST := $(TARGET_DEST)/3pdi/include/instrument_generic

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

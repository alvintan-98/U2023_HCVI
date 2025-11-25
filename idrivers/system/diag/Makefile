include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := system
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION)

CPPSOURCES := $(wildcard *.cpp */*.cpp)

CPPDEFS := \
	-DEXCLUDE_DATACORE \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/src/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/sys/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \
	-I$(GPIB_DIR) \

LIBS := -lvars -ldiags -lCosmLib -lCapWorker -lExternalBus

COPY_SOURCES := $(wildcard *.xml)

UI_SMC_DIR := /vobs/idrivers/system/diag/InstrSpecOptions/InstrSpecOptXML

INSTR_XML_FILES := \
	LTXC_RF32_BRICK.xml \
	LTXC_RF32_HMM.xml \
	LTXC_RAVEN_BRICK.xml \
	LTXC_REDDRAGON_BRICK.xml \
	LTXC_RFMUX_BRICK.xml \

INSTR_SPEC_XML_DIR := $(ARCH_DEST)/unison/dcv/smcplus

INSTR_XML_FILES_DEST := $(addprefix $(INSTR_SPEC_XML_DIR)/, $(INSTR_XML_FILES))

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

prebuild:: $(INSTR_XML_FILES_DEST)

$(INSTR_SPEC_XML_DIR)/%.xml: $(UI_SMC_DIR)/%.xml
	$(copy-file)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

COPY_HEADER := $(addprefix $(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/, $(wildcard *.h))

prebuild::  $(COPY_HEADER)

$(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/%.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h: %.h
	$(copy-file-without-doxygen)

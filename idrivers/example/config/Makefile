include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

EXAMPLE_DEST  := $(TARGET_DEST)/3pdi/InstrumentExample/config
TEMPLATE_DEST := $(TARGET_DEST)/3pdi/template/config
TARGET := LTXC_PHX_EXAMPLE48XX
LIB_DEST := $(TARGET_DEST)/3pdi/$(ARCH_NAME)/plugins/config/optional/PHX/vi_example/$(REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk


prebuild:: \
	$(TEMPLATE_DEST)/Makefile \
	$(EXAMPLE_DEST)/Makefile \
	$(EXAMPLE_DEST)/exampleIsAlive.py \
	$(EXAMPLE_DEST)/ExampleCalDataAccessRdOnly.cpp \
	$(EXAMPLE_DEST)/ExampleCalDataUpdate.cpp \
	$(EXAMPLE_DEST)/SampleBoardCalData.cpp \
	$(EXAMPLE_DEST)/SampleBoardCalData.h \
	$(EXAMPLE_DEST)/SampleBoardSection.cpp \
	$(EXAMPLE_DEST)/SampleBoardSection.h \
	$(EXAMPLE_DEST)/SampleDualSegment_Instrument.cpp \
	$(EXAMPLE_DEST)/SampleDualSegment_Instrument.h \
	$(EXAMPLE_DEST)/SampleFpgaRegDefinition.h \
	$(EXAMPLE_DEST)/SampleModule.cpp \
	$(EXAMPLE_DEST)/SampleModule.h \
	$(EXAMPLE_DEST)/sampleSmash.slot16 \

$(TEMPLATE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/Makefile: 3pdi.Makefile
	$(copy-file)

$(EXAMPLE_DEST)/%: %
	$(copy-file)


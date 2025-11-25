include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := digital
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DPHASE_EXEC_LIB\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS := \
	-lCosmLib\
	-lCoreLib\
	-lobjects\
	-lTesterBus

COPY_SOURCES := DIGITAL_general.xml

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/digital/apps/DIGITAL.h

$(ARCH_DEST)/unison/ltx/include/digital/apps/DIGITAL.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/digital/apps/DIGITAL.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/digital/apps/DIGITAL.h: DIGITAL.h
	$(copy-file-without-doxygen)

prebuild::  $(ARCH_DEST)/unison/ltx/include/digital/apps/DIGITAL_SUPPORT.h

$(ARCH_DEST)/unison/ltx/include/digital/apps/DIGITAL_SUPPORT.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/digital/apps/DIGITAL_SUPPORT.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/digital/apps/DIGITAL_SUPPORT.h: DIGITAL_SUPPORT.h
	$(copy-file-without-doxygen)


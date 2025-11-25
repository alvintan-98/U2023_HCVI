include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := system
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/system/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DEXCLUDE_DATACORE \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/src/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I$(GPIB_DIR) \

COPY_SOURCES := $(wildcard *.xml)

LIBS := -lTesterBus -lExternalBus

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/system/apps/SYSTEM.h

$(ARCH_DEST)/unison/ltx/include/system/apps/SYSTEM.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/system/apps/SYSTEM.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/system/apps/SYSTEM.h: SYSTEM.h
	$(copy-file-without-doxygen)


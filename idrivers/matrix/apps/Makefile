include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := matrix
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/matrix/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DGCC\
	-DV3\
	-DC_PLUSPLUS\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/ \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/support_lib \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/ltx_mtp/ \
	-I/vobs/ltx_mtp/mtplib \

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/matrix/apps/MATRIX.h

$(ARCH_DEST)/unison/ltx/include/matrix/apps/MATRIX.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/matrix/apps/MATRIX.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/matrix/apps/MATRIX.h: MATRIX.h
	$(copy-file-without-doxygen)


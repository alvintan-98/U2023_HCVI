include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := dmm
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dmm/apps/$(IDRIVERS_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/dmm/apps/DMM.h

$(ARCH_DEST)/unison/ltx/include/dmm/apps/DMM.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/dmm/apps/DMM.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/dmm/apps/DMM.h: DMM.h
	$(copy-file-without-doxygen)


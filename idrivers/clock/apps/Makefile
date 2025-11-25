include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := clock
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/clock/apps/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/src/include \
	-I/vobs/bifs/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/clock/apps/CLOCK.h

$(ARCH_DEST)/unison/ltx/include/clock/apps/CLOCK.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/clock/apps/CLOCK.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/clock/apps/CLOCK.h: CLOCK.h
	$(copy-file-without-doxygen)


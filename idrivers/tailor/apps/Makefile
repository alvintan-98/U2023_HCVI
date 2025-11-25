include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := tailor
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/tailor/apps/$(IDRIVERS_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \

prebuild::  $(ARCH_DEST)/unison/ltx/include/tailor/apps/TAILOR.h

$(ARCH_DEST)/unison/ltx/include/tailor/apps/TAILOR.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/tailor/apps/TAILOR.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/tailor/apps/TAILOR.h: TAILOR.h
	$(copy-file-without-doxygen)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


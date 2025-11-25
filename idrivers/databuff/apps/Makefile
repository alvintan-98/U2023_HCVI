include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := databuff
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/databuff/apps/$(IDRIVERS_REVISION)

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/databuff/apps/DATABUFF.h

$(ARCH_DEST)/unison/ltx/include/databuff/apps/DATABUFF.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/databuff/apps/DATABUFF.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/databuff/apps/DATABUFF.h: DATABUFF.h
	$(copy-file-without-doxygen)


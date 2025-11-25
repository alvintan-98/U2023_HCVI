include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := digital
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/diag/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\
	-DPHASE_EXEC_LIB\

CPPINCS := \
	-I/vobs/idrivers \
	-isystem $(BOOST_DIR)/include \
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
	-I/vobs/objects/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/idrivers \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS := \
	-lphx_digital_support\
	-lTesterBus\
	-lCoreLib\
	-lobjects

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

prebuild::  $(ARCH_DEST)/unison/ltx/include/digital/diag/DIGITAL.h

COPY_HEADER := $(addprefix $(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/, $(wildcard *.h))

prebuild::  $(COPY_HEADER)

$(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/%.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h: %.h
	$(copy-file-without-doxygen)

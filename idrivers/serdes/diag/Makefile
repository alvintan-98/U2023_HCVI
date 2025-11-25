include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := serdes
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/serdes/diag/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-isystem $(BOOST_DIR)/include/

WOPTIONS := -Wno-unused-variable

COPY_SOURCES := $(wildcard *.xml)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

COPY_HEADER := $(addprefix $(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/, $(wildcard *.h))

prebuild::  $(COPY_HEADER)

$(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/%.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h: %.h
	$(copy-file-without-doxygen)


include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := tmu
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/tmu/diag/$(IDRIVERS_REVISION)

CPPDEFS := \
	-DC_PLUSPLUS\

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/sys/include \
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
	-isystem $(BOOST_DIR)/include \

COPY_SOURCES := $(wildcard *.xml)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

COPY_HEADER := $(addprefix $(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/, $(wildcard *.h))

prebuild::  $(COPY_HEADER)

$(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/%.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h: %.h
	$(copy-file-without-doxygen)

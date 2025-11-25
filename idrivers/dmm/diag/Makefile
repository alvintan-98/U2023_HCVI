include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := dmm
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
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

COPY_HEADER := $(addprefix $(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/, $(wildcard *.h))

prebuild:: $(COPY_HEADER)

$(ARCH_DEST)/unison/ltx/include/$(TARGET)/diag/%.h: /vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/unison/ltx/include/$(TARGET)/diag/%.h: %.h
	$(copy-file-without-doxygen)

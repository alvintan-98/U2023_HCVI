include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/cbit/dps1/$(DPS1X_REVISION)

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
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
	-I/vobs/vars/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

LIBS:= \
	-lTesterBus

WOPTIONS := -Wno-maybe-uninitialized

COPY_SOURCES:= $(wildcard *.xml)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/cbit/sdu3/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/cosmos \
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
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/src \

LIBS:= -lPhxInfrastruc

WOPTIONS := -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

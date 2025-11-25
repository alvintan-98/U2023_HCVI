include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/support/tmu/$(IDRIVERS_REVISION)
TARGET:= supportTmuPmviIdriver

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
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
	-I/vobs/src \

LDFLAGS += -Wl,--no-undefined

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \


LIBS:= \
	-lltx_mtp_exec -lCosmLib -lev_com -lvars -lTesterBus -lexec -lidrivers -lutlResource -lltx_com

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION)
TARGET:= supportViPmviIdriver

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \

LDFLAGS+= -Wl,--no-undefined

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \

LIBS:= \
	-lvars -lTesterBus -lInstrGeneric -lCoreLib -lCosmLib\
	-lev_com -lexec -lidrivers -lutlResource -lltx_com -lltx_mtp_exec -lLTXC_PHX_PMVIx\

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/vi/pmvix/$(IDRIVERS_REVISION)

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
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
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/lc-comp \

# NOTE: Can not turn LDFLAGS on, as it depends on apps/diag generic CBIT library and EVD_GDTProperty builds in ev_lib and exec_lib
# LDFLAGS += -Wl,--no-undefined

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/vi/$(IDRIVERS_REVISION)/ \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/vis72/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../config/optional/PHX/vis72/$(IDRIVERS_REVISION)/ \

LIBS:= \
	-lInstrGeneric -lCoreLib -lCosmLib -lCosmLib -lTesterBus \
	-lev_com -lvars -lidrivers \
	-lltx_mtp_exec -lexec \
	-lsupportViPmviIdriver \
	-lLTXC_PHX_PMVIx

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

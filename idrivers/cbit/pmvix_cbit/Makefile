include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/cbit/pmvix/$(IDRIVERS_REVISION)

CPPINCS:= \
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
	-I/vobs/src/include

# NOTE: Can not turn LDFLAGS on, as it depends on apps/diag generic CBIT library and EVD_GDTProperty builds in ev_lib and exec_lib
# LDFLAGS += -Wl,--no-undefined

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/cbit/$(IDRIVERS_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../support/cbit/$(IDRIVERS_REVISION) \

LIBS:= \
	-lCosmLib -lTesterBus \
	-lev_com -lvars -lidrivers \
	-lsupportCbitPmviIdriver

WOPTIONS := -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

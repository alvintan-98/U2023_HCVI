include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := -DPHASE_EXEC_LIB

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/source/plugins/include \
	-I/vobs/src/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys/include \
	-I/vobs/source/include/user \
	-I/vobs/objects/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include

TARGET := plugins

#Temporary solution for 64 bit support.Discussed with Ruben Ghafadaryan.
ifeq "$(MBITS)" "-m64"
LIBPATHS += -L/vobs/release/$(ARCH_NAME)/lib64
endif

LIBS := -lCosmLib -lsys -lstgcore_comm_utils 

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

SUB_DIRS := $(wildcard */unit_test)

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

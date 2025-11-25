include /vobs/lc-comp/cosmos/environment/make/base.mk
WOPTIONS += -Wswitch
#-Wall -Wextra

CPPINCS := \
	-I../core \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/objects/uipc/client_lib/idl \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/plugins/include \
    -I/vobs/source/plugins/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ui \
	-I/vobs/ltx_ui \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DLEGACY_BOOLEAN \
	-DENABLE_DEBUG \

TARGET := ubi_impl
TARGET64 := ubi_impl

LIBS += -lstgcore_uipc -pthread -lubi -lobjects -lev_com -lexec \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


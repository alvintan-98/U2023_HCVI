include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := idrivers

CPPDEFS := \
	-DC_PLUSPLUS\
	-DEXCLUDE_DATACORE\
	-DPHASE_EXEC_LIB\

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_mtp/ \
	-I/vobs/ltx_mtp/mtplib \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/src/include \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/diags/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include/

LIBS := \
	-lutlResource \
	-lInfrastrucSupport \
	-lXseriesInfrastruc \
	-lCosmLib \
	-lRfConfig \
	-lstgcore_comm_utils \
	-lstgcore_instancing_utilities \
	$(LICENSING_LIBRARY_ARGS)

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DLINUX_TARGET \
	-DPHASE_EXEC_TOOLS \
	-DNARROWPROTO \
	-DXTFUNCPROTO \

CPPINCS := \
	-I. \
	-I../libHsioCommon \
	-I/vobs/testscape \
	-I/vobs/testscape/Source \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/src/include/VX6 \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers \
	-I/vobs/idrivers/serdes/hsio \
	-I/vobs/idrivers/support_lib/hsio \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/src \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/idrivers/system/diag \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-pthread \

TARGET := hsio_check

INSTDIR := hsio
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/diagnostics/tasklibs/$(INSTDIR)/$(DIAGNOSTICS_REVISION)

LIBPATHS:= \
	-L$(PLUGIN_LIB_DEST) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

LIBS:=\
	-lxs_digital_support \
	-lhsio_common \
	-lDCVLoadboard \
	-lhsio_support \
	-lbifs \
	-lvars \
	-lexec \
	-lidrivers \
	-lutlResource \
	-lCosmLib \
	-lxs_exec \
	-ltpa_hw \
	-lev_com \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

diags:: $(PLUGIN_LIB_DEST)/lib$(TARGET).so


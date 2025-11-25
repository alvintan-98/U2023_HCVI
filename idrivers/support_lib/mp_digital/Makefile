include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION)

CPPSOURCES := \
	$(wildcard */*.cpp)

CPPDEFS:= -DMP_LINUX

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/support_lib \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/bifs/include/dev \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/cosmlib/time \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:=  -lport_support \
	-lLTXC_PHX_MP1 \
	-lTesterBus \
	-lutl_digital \
	-lphx_digital_support \

TARGET:= mp_digital_support

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


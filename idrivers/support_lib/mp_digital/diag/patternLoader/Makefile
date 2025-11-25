include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION)

CPPSOURCES := $(wildcard *.cpp) $(wildcard */*.cpp)

CPPDEFS := -DENABLE_DEBUG

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/sys/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

TARGET := MP1DiagPatternLoader

LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:=  -lMP1DiagPatternParser \
	-lglobal_phx_digital \
	-lphx_digital_support \
	-lexec \
	-lev_com \
	-lmp_digital_support \
	-lLTXC_PHX_MP1 \
	-lCosmLib \
	-lCoreLib \
	-lTesterBus \
	-lInstrGeneric \
	-lport_support \
	-lCap \
	-lCapWorker \
	-lpthread \
	-lsys \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
#include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


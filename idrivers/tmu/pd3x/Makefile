include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := pd3x_tmu
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/tmu/pd3x/$(PD3X_REVISION)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS:= -lTesterBus -lpd_digital_support \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/config/optional/PHX/pd3x/$(PD3X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
#MAKE_PD_TMU    -L$(ARCH_DEST)/plugins/support/pd3x/$(PD3X_REVISION) \
#MAKE_PD_TMU    -Wl,-rpath='$$ORIGIN'/../../../../../support/pd3x/$(PD3X_REVISION) \

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

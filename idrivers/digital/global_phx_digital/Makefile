include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX -DENABLE_DEBUG

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/phx_digital \
	-I/vobs/idrivers/support_lib/include/d96 \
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
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION)/ \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

#warning: inverse dependency order is important
LIBS:= -ld96_digital_support -lTesterBus -lphx_digital_support \
  -lmp_digital_support -ld96_digital_support 

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/idriver.mk


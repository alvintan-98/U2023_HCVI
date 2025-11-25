include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/type_gx/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DSTAGE=3 -DDIAMOND_LINUX -DENABLE_DEBUG

CPPINCS := \
	-I/vobs/idrivers/config/phx_gx1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/gx \
	-I/vobs/idrivers/support_lib/gx_digital \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers/support_lib/gx_digital/cal_support \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/ima/system/src/SubflowSync \
	-I/vobs/release/include/subflowsync_client/idl \

LIBS:=  -lgx_digital_support -lTesterBus

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

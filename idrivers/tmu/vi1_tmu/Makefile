include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/optional/tmu/vi1_tmu/$(VI1_VIS16_REVISION)
CPPDEFS := \
	-DC_PLUSPLUS\
	-DDIAMOND_LINUX \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/common \
	-I/vobs/idrivers \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/vi1_vis16/$(VI1_VIS16_REVISION) \

LIBS := -lUTLSupport -lVIS16services -lDMDDevice

COPY_SOURCES:= $(wildcard *.xml)

WOPTIONS := -Wno-switch -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

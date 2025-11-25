include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/DMD/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

INFRASTRUCTURE_TYPE:= DMD
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_VIS16
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/vi1_vis16/$(VI1_VIS16_REVISION)

LIBS:= -lDmdInfrastruc -lDiamondInit -lVIS16services

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
